#include "../tools/assembler/Assembler/Assembler.h"

#include <cassert>
#include <iostream>
#include <fstream>
#include <cstdio>

void TestAssembler()
{
    Assembler assembler;

    {
        auto rom =
            assembler.Assemble(
                "NOP\n"
                "HLT\n"
            );

        assert(rom.size() == 2);

        assert(rom[0] == 0x00);
        assert(rom[1] == 0xFF);
    }

    {
        auto rom =
            assembler.Assemble(
                "PUSH A\n"
                "POP A\n"
            );

        assert(rom.size() == 4);

        assert(rom[0] == 0x20);
        assert(rom[1] == 0x00);

        assert(rom[2] == 0x21);
        assert(rom[3] == 0x00);
    }

    {
        auto rom =
            assembler.Assemble(
                "LOAD A, 1000h\n"
                "STORE A, 2000h\n"
            );

        assert(rom.size() == 8);

        assert(rom[0] == 0x11);
        assert(rom[1] == 0x00);
        assert(rom[2] == 0x00);
        assert(rom[3] == 0x10);

        assert(rom[4] == 0x12);
        assert(rom[5] == 0x00);
        assert(rom[6] == 0x00);
        assert(rom[7] == 0x20);
    }

    {
        auto rom =
            assembler.Assemble(
                "MOV A, B\n"
                "ADD A, B\n"
                "SUB A, B\n"
                "CMP A, B\n"
            );

        assert(rom.size() == 12);

        assert(rom[0]  == 0x10);
        assert(rom[3]  == 0x32);
        assert(rom[6]  == 0x33);
        assert(rom[9]  == 0x40);
    }

    {
        auto rom =
            assembler.Assemble(
                "CALL 2000h\n"
                "JMP 4000h\n"
                "JZ 4000h\n"
                "JNZ 4000h\n"
                "RET\n"
            );

        assert(rom.size() == 13);

        assert(rom[0]  == 0x22);
        assert(rom[3]  == 0x41);
        assert(rom[6]  == 0x42);
        assert(rom[9]  == 0x43);
        assert(rom[12] == 0x23);
    }

    {
        std::ofstream file(
            "test.a8s"
        );

        file
            << "MOV A, B\n"
            << "HLT\n";

        file.close();

        auto rom =
            assembler.AssembleFile(
                "test.a8s"
            );

        assert(rom.size() == 4);

        assert(rom[0] == 0x10);
        assert(rom[1] == 0x00);
        assert(rom[2] == 0x01);
        assert(rom[3] == 0xFF);

        std::remove("test.a8s");
    }

    {
        std::ofstream source(
            "test.a8s"
        );

        source
            << "MOV A, B\n"
            << "HLT\n";

        source.close();

        bool result =
            assembler.AssembleFile(
                "test.a8s",
                "test.az8"
            );

        assert(result);

        std::ifstream rom(
            "test.az8",
            std::ios::binary
        );

        assert(rom.good());

        unsigned char bytes[4];

        rom.read(
            reinterpret_cast<char*>(bytes),
            4
        );

        assert(bytes[0] == 0x10);
        assert(bytes[1] == 0x00);
        assert(bytes[2] == 0x01);
        assert(bytes[3] == 0xFF);

        rom.close();

        std::remove("test.a8s");
        std::remove("test.az8");
    }

    // ========================================
    // Test : propagation des erreurs du Parser
    // ========================================

    {
        auto result = assembler.AssembleDetailed(
            "NOP\n"
            "MOV A\n"
            "HLT\n"
        );

        // L'assemblage doit échouer
        assert(!result.success);

        // Aucun octet ne doit être généré
        assert(result.bytes.empty());

        // Un diagnostic doit être disponible
        assert(!result.error.empty());

        // L'erreur doit être localisée
        assert(result.line == 2);
        assert(result.column == 1);
    }

    // ========================================
    // Test : erreur de lecture du fichier source
    // ========================================

    {
        auto result = assembler.AssembleFileDetailed(
            "fichier_inexistant.a8s"
        );

        assert(!result.success);
        assert(result.bytes.empty());
        assert(!result.error.empty());

        assert(result.line == 0);
        assert(result.column == 0);
    }

    // ========================================
    // Test : erreur syntaxique dans un fichier
    // ========================================

    {
        std::ofstream source("test_invalid.a8s");

        assert(source.is_open());

        source
            << "NOP\n"
            << "MOV A\n"
            << "HLT\n";

        source.close();

        auto result = assembler.AssembleFileDetailed(
            "test_invalid.a8s"
        );

        assert(!result.success);
        assert(result.bytes.empty());
        assert(!result.error.empty());

        assert(result.line == 2);
        assert(result.column == 1);

        std::remove("test_invalid.a8s");
    }

    std::cout << "[PASS] Assembler\n";
}