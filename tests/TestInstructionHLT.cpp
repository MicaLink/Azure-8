#include "../src/Azure8/CPU.h"
#include "../src/Azure8/Memory.h"

#include <cassert>

void TestHLT()
{
    //-------------------------------------------------
    // Execute HLT
    //-------------------------------------------------
    {
        CPU cpu;
        Memory memory;

        cpu.Reset();
        memory.Reset();

        memory.Write8(0x0000, 0xFF);

        assert(cpu.IsHalted() == false);

        cpu.Step(memory);

        assert(cpu.IsHalted() == true);
    }

    //-------------------------------------------------
    // Program Counter Update
    //-------------------------------------------------
    {
        CPU cpu;
        Memory memory;

        cpu.Reset();
        memory.Reset();

        memory.Write8(0x0000, 0xFF);

        const u16 pcBefore = cpu.GetPC();

        cpu.Step(memory);

        assert(cpu.GetPC() == pcBefore + 1);
    }

    //-------------------------------------------------
    // Flags Unchanged
    //-------------------------------------------------
    {
        CPU cpu;
        Memory memory;

        cpu.SetFlag(FLAG_ZERO);
        cpu.SetFlag(FLAG_NEGATIVE);

        const u8 flagsBefore = cpu.GetFlags();

        memory.Write8(0x0000, 0xFF);

        assert(cpu.GetFlags() == flagsBefore);
    }
}