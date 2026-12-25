# Ghidra Jython headless script.
from ghidra.app.decompiler import DecompInterface
from ghidra.program.model.symbol import RefType

anchors = [0x0800295c, 0x080064a6, 0x080064aa, 0x080038a8,
           0x08003a28, 0x08003852, 0x0800357c, 0x080053d8]
targets = [0x200000eb, 0x200000ec, 0x200000ed, 0x200003ec,
           0x40010818, 0x40010c18, 0x40011018,
           0x40010828, 0x40010c28, 0x40011028]
fm = currentProgram.getFunctionManager()
rm = currentProgram.getReferenceManager()
ctx = currentProgram.getProgramContext()
thumb = ctx.getRegister("TMode")
funcs = {}
for n in anchors:
    a = toAddr(n)
    if thumb:
        from java.math import BigInteger
        ctx.setValue(thumb, a, a, BigInteger.ONE)
    disassemble(a)
    f = fm.getFunctionAt(a)
    if f is None:
        f = createFunction(a, None)
    if f:
        funcs[str(f.getEntryPoint())] = f

# Resolve literal pool references to SRAM status and GPIO registers.
mem = currentProgram.getMemory()
with open(getScriptArgs()[0], "w") as out:
    out.write("Image base: %s\n" % currentProgram.getImageBase())
    for n in anchors + targets:
        a = toAddr(n)
        out.write("\nTarget %s\n" % a)
        for ref in rm.getReferencesTo(a):
            src = ref.getFromAddress()
            out.write("  %s %s\n" % (src, ref.getReferenceType()))
            f = fm.getFunctionContaining(src)
            if f and src.getOffset() >= 0x08002800:
                funcs[str(f.getEntryPoint())] = f
    for n in range(0x08002800, 0x08020000, 4):
        a = toAddr(n)
        v = mem.getInt(a) & 0xffffffff
        if 0x200000c0 <= v <= 0x200000ef or 0x40010800 <= v < 0x40010840 or 0x40010c00 <= v < 0x40010c40 or 0x40011000 <= v < 0x40011040:
            for ref in rm.getReferencesTo(a):
                src = ref.getFromAddress()
                f = fm.getFunctionContaining(src)
                out.write("Literal %08x = %08x referenced by %s\n" % (n,v,src))
                if f:
                    funcs[str(f.getEntryPoint())] = f
    d = DecompInterface()
    d.openProgram(currentProgram)
    for key in sorted(funcs):
        f = funcs[key]
        out.write("\nFUNCTION %s %s\n" % (key,f.getName()))
        res = d.decompileFunction(f, 30, monitor)
        if res.decompileCompleted():
            out.write(res.getDecompiledFunction().getC())
        else:
            out.write("Decompile failed: %s\n" % res.getErrorMessage())
    d.dispose()
