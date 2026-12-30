//@category AT32
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;
import java.math.BigInteger;

public class SeedAT32 extends GhidraScript {
    public void run() throws Exception {
        if (getInt(toAddr(0x08005004L)) != 0x0800531d) {
            throw new Exception("Unexpected Reset_Handler at 0x08005004");
        }
        MemoryBlock ram = currentProgram.getMemory().createUninitializedBlock("SRAM", toAddr(0x20000000L), 0x38000, false);
        ram.setWrite(true);
        MemoryBlock periph = currentProgram.getMemory().createUninitializedBlock("PERIPH", toAddr(0x40000000L), 0x30000, false);
        periph.setWrite(true); periph.setVolatile(true);
        MemoryBlock rom = currentProgram.getMemory().getBlock(toAddr(0x08005000L));
        rom.setWrite(false); rom.setExecute(true);
        currentProgram.getProgramContext().setValue(
            currentProgram.getRegister("TMode"), rom.getStart(), rom.getEnd(), BigInteger.ONE);

        Object[][] seeds = new Object[][] {
            {0x0800531cL, "Reset_Handler"},
            {0x08009594L, "NMI_Handler"},
            {0x08009538L, "HardFault_Handler"},
            {0x0800953eL, "MemManage_Handler"},
            {0x08007f92L, "BusFault_Handler"},
            {0x0800a0e4L, "UsageFault_Handler"},
            {0x08009af4L, "SVC_Handler"},
            {0x0800897cL, "DebugMon_Handler"},
            {0x0800962cL, "PendSV_Handler"},
            {0x08009b1cL, "SysTick_Handler"},
            {0x08008638L, "DMA1_Ch1_IRQHandler"},
            {0x08009d98L, "UART4_IRQHandler"},
            {0x08009dbcL, "UART5_IRQHandler"},
            {0x08008774L, "DMA2_Ch3_IRQHandler"},
        };
        for (Object[] row : seeds) {
            Address a = toAddr((Long)row[0]);
            String name = (String)row[1];
            addEntryPoint(a);
            disassemble(a);
            var f = getFunctionAt(a);
            if (f == null) f = createFunction(a, name);
            if (f != null) f.setName(name, SourceType.USER_DEFINED);
        }
    }
}
