#include "../src/Azure8/CPU.h"
#include "../src/Azure8/Memory.h"

#include <cassert>

void TestInvalidOpcode()
{

    //-------------------------------------------------
    // Invalid Opcode Halts CPU
    //-------------------------------------------------
    {
        CPU cpu;
        Memory memory;

        cpu.Reset();
        memory.Reset();

        memory.Write8(0x0000, 0xAB);

        assert(cpu.IsHalted() == false);

        cpu.Step(memory);

        assert(cpu.IsHalted() == true);
    }
}