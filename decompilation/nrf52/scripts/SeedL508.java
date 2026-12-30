//@category L508
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;
import java.math.BigInteger;
import java.nio.file.*;
import java.util.*;

public class SeedL508 extends GhidraScript {
    public void run() throws Exception {
        if (getInt(toAddr(0x26004)) != 0x263c1) throw new Exception("Wrong firmware base or image");
        MemoryBlock ram = currentProgram.getMemory().createUninitializedBlock("SRAM", toAddr(0x20000000L), 65536, false);
        ram.setWrite(true);
        MemoryBlock rom = currentProgram.getMemory().getBlock(toAddr(0x26000));
        rom.setWrite(false); rom.setExecute(true);
        currentProgram.getProgramContext().setValue(currentProgram.getRegister("TMode"), rom.getStart(),rom.getEnd(), BigInteger.ONE);
        for(String s : Files.readAllLines(Paths.get(getScriptArgs()[0]))) {
            if(s.isBlank() || s.startsWith("#")) continue;
            String[] cols=s.split(" +");
            Address a=toAddr(Long.parseLong(cols[0],16));
            addEntryPoint(a); disassemble(a);
            var f=getFunctionAt(a);
            if(f==null) f=createFunction(a,cols.length==1?null:cols[1]);
            if(f!=null && cols.length>1) f.setName(cols[1],SourceType.USER_DEFINED);
        }
    }
}
