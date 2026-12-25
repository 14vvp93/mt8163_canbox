// Headless GPIO and status audit.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import java.math.BigInteger;
import java.io.PrintWriter;
import java.util.TreeMap;

public class OutputAudit extends GhidraScript {
    private final TreeMap<String, Function> functions = new TreeMap<>();
    private void collect(Function f) {
        if (f != null && f.getEntryPoint().getOffset() >= 0x08000000)
            functions.put(f.getEntryPoint().toString(), f);
    }
    private void refs(Address a, PrintWriter out) {
        for (Reference ref : getReferencesTo(a)) {
            out.println("  " + ref.getFromAddress() + " " + ref.getReferenceType());
            collect(getFunctionContaining(ref.getFromAddress()));
        }
    }
    // Resolve constant address expressions without treating loaded RAM as constant.
    private Long addressOf(ghidra.program.model.pcode.Varnode v,int depth) {
        if(v==null || depth>20)return null;
        if(v.isConstant())return v.getOffset();
        if(v.getAddress().isMemoryAddress() && v.getOffset()>=0x08000000L &&
           v.getOffset()+v.getSize()<=0x08020000L && v.getSize()==4) {
            try { return Integer.toUnsignedLong(currentProgram.getMemory().getInt(toAddr(v.getOffset()))); }
            catch(Exception e) { return null; }
        }
        var op=v.getDef();
        if(op==null)return null;
        String m=op.getMnemonic();
        if(m.equals("LOAD")) {
            Long p=addressOf(op.getInput(1),depth+1);
            if(p!=null && p>=0x08000000L && p<=0x0801fffcL && v.getSize()==4) {
                try { return Integer.toUnsignedLong(currentProgram.getMemory().getInt(toAddr(p))); }
                catch(Exception e) { return null; }
            }
            return null;
        }
        if(m.equals("MULTIEQUAL")) {
            Long first=addressOf(op.getInput(0),depth+1);
            if(first==null)return null;
            for(int i=1;i<op.getNumInputs();i++)
                if(!first.equals(addressOf(op.getInput(i),depth+1)))return null;
            return first;
        }
        if(op.getNumInputs()==0)return null;
        Long a=addressOf(op.getInput(0),depth+1);
        if(a==null)return null;
        if(m.equals("COPY") || m.equals("CAST") || m.equals("INT_ZEXT"))return a;
        if(op.getNumInputs()<2)return null;
        Long b=addressOf(op.getInput(1),depth+1);
        if(b==null)return null;
        if(m.equals("INT_ADD") || m.equals("PTRSUB"))return (a+b)&0xffffffffL;
        if(m.equals("INT_SUB"))return (a-b)&0xffffffffL;
        if(m.equals("PTRADD") && op.getNumInputs()==3) {
            Long scale=addressOf(op.getInput(2),depth+1);
            return scale==null?null:(a+b*scale)&0xffffffffL;
        }
        return null;
    }
    private void reportAccess(PrintWriter out,Function f,ghidra.program.model.pcode.PcodeOp op,long a,int size,String kind) {
        if((a<0x200000eeL && a+size>0x200000eaL) ||
           (a<0x20000404L && a+size>0x200003b4L) ||
           (a>=0x40010800L && a<0x40011400L) ||
           (a>=0x40007000L && a<0x40007040L) || a==0xe000ed10L)
            out.printf("ACCESS %s %s %s %08x size=%d %s%n",f.getEntryPoint(),op.getSeqnum().getTarget(),kind,a,size,op);
    }
    public void run() throws Exception {
        long[] anchors = {0x0800015c,0x08000490,0x0800295c,0x080064a6,0x080064aa,0x080038a8,
            0x08003a28,0x08003850,0x0800357c,0x080053d8,
            0x08002948,0x080029e4,0x08002a08,0x08002a60,0x08004ca0,0x08004f60,0x08004f88,0x08004ccc,
            0x080039c4,0x080039e2,0x08002cac,0x08007624,0x080077cc,0x08007880,0x08005e50,0x08005e88,0x08005f34,0x08005f6c,0x08005fe6,0x08002be4,0x08002c50};
        long[] targets = {0x200000eb,0x200000ec,0x200000ed,0x200003ec,
            0x40010818,0x40010c18,0x40011018,0x40010828,0x40010c28,0x40011028};
        var ctx = currentProgram.getProgramContext();
        var thumb = ctx.getRegister("TMode");
        for (long n : anchors) {
            Address a = toAddr(n);
            if (getInstructionAt(a) == null) {
                if (thumb != null) ctx.setValue(thumb,a,a,BigInteger.ONE);
                disassemble(a);
            }
            Function f = getFunctionContaining(a);
            if (f == null) f = createFunction(a,null);
            collect(f);
        }
        // Seed indirect CAN handlers from the dispatcher literal.
        var memory = currentProgram.getMemory();
        long table = Integer.toUnsignedLong(memory.getInt(toAddr(0x08002cdc)));
        StringBuilder dispatch = new StringBuilder();
        // Decode the verified scatter-load stream, with strict bounds.
        byte[] ram = new byte[0x5f4];
        long packedPos=0x08007b7c;
        int ramPos=0;
        while(ramPos<ram.length) {
            int tag=memory.getByte(toAddr(packedPos++))&255;
            int literal=tag&7;
            if(literal==0) literal=memory.getByte(toAddr(packedPos++))&255;
            int count=tag>>>4;
            if(count==0) count=memory.getByte(toAddr(packedPos++))&255;
            if(literal==0 || packedPos+literal-1>0x08007d2c || ramPos+literal-1>ram.length)
                throw new Exception("Invalid scatter literal");
            for(int i=1;i<literal;i++) ram[ramPos++]=memory.getByte(toAddr(packedPos++));
            int distance=0;
            if((tag&8)!=0) {
                distance=memory.getByte(toAddr(packedPos++))&255;
                count+=2;
                if(distance==0 || distance>ramPos) throw new Exception("Invalid scatter distance");
            }
            if(packedPos>0x08007d2c || ramPos+count>ram.length) throw new Exception("Invalid scatter extent");
            for(int i=0;i<count;i++) { ram[ramPos]=(distance==0?0:ram[ramPos-distance]); ramPos++; }
        }
        var rb=java.nio.ByteBuffer.wrap(ram).order(java.nio.ByteOrder.LITTLE_ENDIAN);
        dispatch.append(String.format("SRAM decoded %d bytes, source end %08x%n",ramPos,packedPos));
        for(int off=0x574;off+8<=ram.length;off+=8) {
            long id=Integer.toUnsignedLong(rb.getInt(off));
            long ptr=Integer.toUnsignedLong(rb.getInt(off+4));
            if(id==0 && ptr==0) break;
            if(id>0x7ff || ptr<0x08002801 || ptr>=0x08020000 || (ptr&1)==0)
                throw new Exception("Invalid decoded CAN table");
            Address a=toAddr(ptr&~1L);
            dispatch.append(String.format("CAN %03x -> %s%n",id,a));
            if(getInstructionAt(a)==null) {
                if(thumb!=null) ctx.setValue(thumb,a,a,BigInteger.ONE);
                disassemble(a);
            }
            Function f=getFunctionContaining(a);
            if(f==null) f=createFunction(a,null);
            collect(f);
        }
        dispatch.append(String.format("SRAM status EA-ED: %02x %02x %02x %02x%n",ram[0xea]&255,ram[0xeb]&255,ram[0xec]&255,ram[0xed]&255));
        analyzeChanges(currentProgram);
        try (PrintWriter out = new PrintWriter(getScriptArgs()[0])) {
            out.println("Image base: " + currentProgram.getImageBase());
            for(long n=0x08007b5c;n<0x08007b7c;n+=16) {
                long src=Integer.toUnsignedLong(memory.getInt(toAddr(n)));
                long dst=Integer.toUnsignedLong(memory.getInt(toAddr(n+4)));
                long len=Integer.toUnsignedLong(memory.getInt(toAddr(n+8)));
                long fn=Integer.toUnsignedLong(memory.getInt(toAddr(n+12)));
                out.printf("SCATTER %08x src=%08x dst=%08x len=%08x fn=%08x%n",n,src,dst,len,fn);
                if(src>=0x08002800 && src<0x08020000 && dst>=0x20000000 && dst<0x20010000) {
                    for(long a=src;a<Math.min(src+256,0x08020000);a+=4)
                        out.printf("SCATTER DATA %08x %08x%n",a,memory.getInt(toAddr(a)));
                }
            }
            // Resolve reset trampoline and dump startup words for scatter-load analysis.
            for (long n=0x0800295c;n<0x08002a68;n+=4)
                out.printf("STARTUP %08x %08x%n",n,memory.getInt(toAddr(n)));
            for (long slot : new long[]{0x08002978,0x0800297c}) {
                long ptr=Integer.toUnsignedLong(memory.getInt(toAddr(slot)));
                out.printf("RESET TARGET %08x -> %08x%n",slot,ptr);
                if (ptr>=0x08002801 && ptr<0x08020000 && (ptr&1)!=0) {
                    Address a=toAddr(ptr&~1L);
                    if (getInstructionAt(a)==null) {
                        if (thumb!=null) ctx.setValue(thumb,a,a,BigInteger.ONE);
                        disassemble(a);
                    }
                    Function f=getFunctionContaining(a);
                    if(f==null) f=createFunction(a,null);
                    collect(f);
                }
            }
            analyzeChanges(currentProgram);
            for(long n=0x08002800;n<0x08020000;n+=4) {
                long v=Integer.toUnsignedLong(memory.getInt(toAddr(n)));
                if(v==0x20000574 || v==0x08004ca1 || v==0x08004f61 ||
                   (v>=0x20000000 && v<=0x20000600 && n>=0x08008000)) {
                    out.printf("INIT CANDIDATE %08x %08x%n",n,v);
                    for(int d=-16;d<=16;d+=4)
                        if(n+d>=0x08002800 && n+d<0x08020000)
                            out.printf("  %08x %08x%n",n+d,memory.getInt(toAddr(n+d)));
                }
            }
            out.println("Dispatcher table: " + Long.toHexString(table));
            out.print(dispatch);
            out.printf("INITIAL SERIAL BYTE 200003c7 = %02x%n",ram[0x3c7]&255);
            for (long n : anchors) { out.println("Target " + toAddr(n)); refs(toAddr(n),out); }
            for (long n : targets) { out.println("Target " + toAddr(n)); refs(toAddr(n),out); }
            var mem = currentProgram.getMemory();
            for (long n=0x08002800;n<0x08020000;n+=4) {
                long v = Integer.toUnsignedLong(mem.getInt(toAddr(n)));
                if ((v>=0x20000000 && v<=0x20000600) ||
                    (v>=0x40010800 && v<0x40010840) ||
                    (v>=0x40010c00 && v<0x40010c40) ||
                    (v>=0x40011000 && v<0x40011040)) {
                    out.printf("Literal %08x = %08x%n",n,v);
                    refs(toAddr(n),out);
                }
            }
            // Resolve literal loads and print instructions for every GPIO helper caller.
            for(long helper:new long[]{0x080064a6,0x080064aa}) {
                for(Reference ref:getReferencesTo(toAddr(helper))) {
                    Address site=ref.getFromAddress();
                    out.println("GPIO CALL "+site+" -> "+toAddr(helper));
                    var ins=getInstructionAt(site);
                    if(ins==null) continue;
                    for(int k=0;k<12 && ins.getPrevious()!=null;k++) ins=ins.getPrevious();
                    for(int k=0;k<16 && ins!=null;k++,ins=ins.getNext()) {
                        out.println("  "+ins.getAddress()+" "+ins);
                        for(Reference rr:ins.getReferencesFrom()) {
                            Address a=rr.getToAddress();
                            if(a.getOffset()>=0x08002800 && a.getOffset()<0x08007d2c && rr.getReferenceType().isData())
                                out.printf("    literal %s = %08x%n",a,memory.getInt(a));
                        }
                    }
                }
            }
            // Inspect GPIO configuration and input register accesses.
            for(long helper:new long[]{0x0800633c}) {
                out.println("GPIO CONFIG HELPER "+toAddr(helper));
                refs(toAddr(helper),out);
                for(Reference ref:getReferencesTo(toAddr(helper))) {
                    out.println("GPIO CONFIG CALL "+ref.getFromAddress());
                    var ins=getInstructionAt(ref.getFromAddress());
                    if(ins==null)continue;
                    for(int k=0;k<32 && ins.getPrevious()!=null;k++)ins=ins.getPrevious();
                    for(int k=0;k<35 && ins!=null;k++,ins=ins.getNext())
                        out.println("  "+ins.getAddress()+" "+ins);
                }
            }
            for(long n=0x08002800;n<0x08007d2c;n+=4) {
                long v=Integer.toUnsignedLong(memory.getInt(toAddr(n)));
                if(v==0x40010810 || v==0x40010c10 || v==0x40011010 ||
                   (v>=0x40010400 && v<0x40010440) ||
                   (v>=0x40020800 && v<0x40020900)) {
                    out.printf("INPUT/EXTI/ADC LITERAL %08x = %08x%n",n,v);
                    refs(toAddr(n),out);
                }
            }
            for(long n:new long[]{0x08005f2c,0x08005f30,0x08002ca4,0x08002ca8})
                out.printf("QUALIFICATION WORD %08x = %08x%n",n,memory.getInt(toAddr(n)));
            for(long n=0x08002800;n<0x08007d2c;n+=4) {
                long v=Integer.toUnsignedLong(memory.getInt(toAddr(n)));
                if(v>=0x08008000 && v<0x08020000) {
                    out.printf("FLASH REGION LITERAL %08x = %08x%n",n,v);
                    refs(toAddr(n),out);
                }
            }
            // Collect callers of ADC and EXTI functions for input provenance.
            for(long n:new long[]{0x08002be4,0x08005e50,0x08005f34,0x08005fe6})
                refs(toAddr(n),out);
            // Bootloader flash boundaries and references, separate from application.
            for(long n=0x08000000;n<0x08002800;n+=4) {
                long v=Integer.toUnsignedLong(memory.getInt(toAddr(n)));
                if((v>=0x08002800 && v<=0x08020000 && (v&0x7ff)==0) ||
                   (v>=0x40022000 && v<0x40022040) ||
                   v==0x800 || v==0x1d800 || v==0x1c800) {
                    out.printf("BOOT BOUNDARY %08x = %08x%n",n,v);
                    refs(toAddr(n),out);
                }
            }
            var bootFunctions=currentProgram.getFunctionManager().getFunctions(true);
            while(bootFunctions.hasNext()) {
                Function f=bootFunctions.next();
                if(f.getEntryPoint().getOffset()>=0x08002800)break;
                collect(f);
            }
            // Resolve status aliases through decompiler high p-code, including
            // constant base plus offset accesses and direct global operands.
            var all=currentProgram.getFunctionManager().getFunctions(true);
            while(all.hasNext()) {
                Function f=all.next();
                if(f.getEntryPoint().getOffset()>=0x08002800)collect(f);
            }
            DecompInterface d = new DecompInterface();
            try {
                if (!d.openProgram(currentProgram)) throw new Exception("Decompiler open failed");
                int count=0;
                for (Function f : functions.values()) {
                    out.println("\nFUNCTION " + f.getEntryPoint() + " " + f.getName());
                    var res = d.decompileFunction(f,30,monitor);
                    if (res.decompileCompleted()) {
                        String code=res.getDecompiledFunction().getC();
                        if(f.getEntryPoint().getOffset()<0x08002800 || code.contains("DAT_080") || code.contains("200000ed"))
                            out.println(code);
                        var high=res.getHighFunction();
                        if(high!=null) {
                            var ops=high.getPcodeOps();
                            while(ops.hasNext()) {
                                var op=ops.next();
                                String mnemonic=op.getMnemonic();
                                if(mnemonic.equals("LOAD") || mnemonic.equals("STORE")) {
                                    Long a=addressOf(op.getInput(1),0);
                                    if(a!=null) {
                                        int size=mnemonic.equals("LOAD")?op.getOutput().getSize():op.getInput(2).getSize();
                                        reportAccess(out,f,op,a,size,mnemonic);
                                    }
                                }
                                if(mnemonic.equals("CALL") || mnemonic.equals("CALLIND"))
                                    out.println("CALL EDGE "+f.getEntryPoint()+" "+op.getSeqnum().getTarget()+" "+op);
                                if(mnemonic.equals("CALL")) {
                                    StringBuilder resolved=new StringBuilder();
                                    boolean relevant=false;
                                    for(int k=1;k<op.getNumInputs();k++) {
                                        Long v=addressOf(op.getInput(k),0);
                                        resolved.append(" arg").append(k).append("=").append(v==null?"?":Long.toHexString(v));
                                        if(v!=null && ((v>=0x20000300L && v<0x20000404L) || (v>=0x20000000L && v<=0x200000edL))) relevant=true;
                                    }
                                    if(relevant)out.println("STRUCT CALL "+f.getEntryPoint()+" "+op.getSeqnum().getTarget()+" "+op.getInput(0)+resolved);
                                    for(int k=1;k<op.getNumInputs();k++) {
                                        Long a=addressOf(op.getInput(k),0);
                                        if(a!=null && ((a>=0x20000000L && a<0x20002700L) ||
                                            (a>=0x40000000L && a<0x40030000L)))
                                            out.printf("CALL ARG %s %s target=%s arg=%d value=%08x%n",
                                                f.getEntryPoint(),op.getSeqnum().getTarget(),op.getInput(0),k,a);
                                    }
                                }
                                var dst=op.getOutput();
                                if(dst!=null && dst.getAddress().isMemoryAddress())
                                    reportAccess(out,f,op,dst.getOffset(),dst.getSize(),"DIRECT WRITE");
                                for(int k=0;k<op.getNumInputs();k++) {
                                    var src=op.getInput(k);
                                    if(src!=null && src.getAddress().isMemoryAddress())
                                        reportAccess(out,f,op,src.getOffset(),src.getSize(),"DIRECT READ");
                                }
                                for(int k=0;k<op.getNumInputs();k++) {
                                    var v=op.getInput(k);
                                    if(v==null)continue;
                                    long a=v.getOffset();
                                    if(a>=0x200000e8 && a<=0x200000ef)
                                        out.println("STATUS OPERAND "+f.getEntryPoint()+" "+op.getSeqnum().getTarget()+" "+op);
                                }
                            }
                        }
                        count++;
                    } else out.println("Decompile failed: " + res.getErrorMessage());
                }
                if (count == 0) throw new Exception("No functions decompiled");
                out.println("AUDIT COMPLETE " + count);
            } finally { d.dispose(); }
        }
    }
}
