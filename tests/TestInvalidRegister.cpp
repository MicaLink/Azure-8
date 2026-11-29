#include "../src/Azure8/CPU.h"

#include <cassert>

void TestInvalidRegister()
{

    //-------------------------------------------------
    // Invalid Register Access
    //-------------------------------------------------
    {
        CPU cpu;

        cpu.Reset();

        assert(cpu.IsHalted() == false);

        cpu.GetRegister(0xFF);

        assert(cpu.HasRegisterError());
        assert(cpu.IsHalted());
    }
}