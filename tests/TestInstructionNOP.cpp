#include "../src/Azure8/CPU.h"
#include "../src/Azure8/Memory.h"

#include <cassert>

void TestNOP()
{
    //-------------------------------------------------
    // Execute NOP
    //-------------------------------------------------
    {
        CPU cpu;
        Memory memory;

        cpu.Reset();
        memory.Reset();

        memory.Write8(0x0000, 0x00);

        const u16 pcBefore = cpu.GetPC();
        
        cpu.Step(memory);

        assert(cpu.GetPC() == pcBefore + 1);
        assert(cpu.IsHalted() == false);
    }

    //-------------------------------------------------
    // Flags Unchanged
    //-------------------------------------------------
    {
        CPU cpu;
        Memory memory;

        cpu.Reset();
        memory.Reset();

        cpu.SetFlag(FLAG_ZERO);
        cpu.SetFlag(FLAG_CARRY);

        const u8 flagsBefore = cpu.GetFlags();

        memory.Write8(0x0000, 0x00);

        cpu.Step(memory);

        assert(cpu.GetFlags() == flagsBefore);
    }
}