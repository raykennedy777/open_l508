//@category AT32
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;
import java.util.*;

public class ExportAT32 extends GhidraScript {
    public void run() throws Exception {
        String out = getScriptArgs()[0];
        DecompInterface dc = new DecompInterface();
        dc.openProgram(currentProgram);
        int count = 0, ok = 0;
        try (PrintWriter c = new PrintWriter(out + "/AT32.c");
             PrintWriter t = new PrintWriter(out + "/functions.tsv");
             PrintWriter a = new PrintWriter(out + "/thumb.txt")) {
            c.println("/* Ghidra pseudocode for Magene L508 AT32F403A radar DSP v0.112 (ea64fb9). */");
            t.println("address\tname\tbytes\tdecompiled\tdirect_calls");
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                monitor.checkCancelled();
                count++;
                var res = dc.decompileFunction(f, 20, monitor);
                var calls = new TreeSet<String>();
                for (var g : f.getCalledFunctions(monitor)) calls.add(g.getName());
                boolean done = res.decompileCompleted() && res.getDecompiledFunction() != null;
                t.println(f.getEntryPoint() + "\t" + f.getName() + "\t" + f.getBody().getNumAddresses() + "\t" + done + "\t" + String.join(",", calls));
                String title = "/* " + f.getEntryPoint() + "  " + f.getName() + " */";
                c.println("\n" + title);
                a.println("\n" + title);
                if (done) { ok++; c.println(res.getDecompiledFunction().getC()); }
                else c.println("/* No decompilation */");
                for (Instruction i : currentProgram.getListing().getInstructions(f.getBody(), true)) {
                    a.println(i.getAddress() + "  " + i);
                }
            }
        } finally {
            dc.dispose();
        }
        println("AT32 exported " + ok + " decompilations for " + count + " functions");
    }
}
