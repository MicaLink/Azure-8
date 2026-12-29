#include "../assembler/Assembler/Assembler.h"

#define NOMINMAX
#include <Windows.h>

#include <iostream>
#include <string>
#include <vector>
#include <climits>

// ========================================
// Affichage Unicode sur la sortie standard
// ========================================

static bool PrintUnicode(const std::wstring text)
{
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);

    if (output == INVALID_HANDLE_VALUE || output == nullptr)
        return false;

    DWORD mode = 0;

    if (GetConsoleMode(output, &mode))
    {
        // Sortie directe en UTF-16 vers la console Windows
        size_t offset = 0;

        while (offset < text.size())
        {
            DWORD remaining = static_cast<DWORD>((text.size() - offset) > 32768 ? 32768 : (text.size() - offset));

            DWORD written = 0;

            if (!WriteConsoleW(output, text.data() + offset, remaining, &written, nullptr) || written == 0)
                return false;

            offset += written;
        }
        
        return true;
    }

    // Convertir en UTF-8 pour une sortie redirigée
    if (text.empty())
        return true;

    if (text.size() > static_cast<size_t>(INT_MAX))
        return false;

    int required = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);

    if (required <= 0)
        return false;

    std::string utf8(static_cast<size_t>(required), '\0');

    int converted = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.data(), static_cast<int>(text.size()), &utf8[0], required, nullptr, nullptr);

    if (converted != required)
        return false;

    size_t offset = 0;

    while (offset < utf8.size())
    {
        DWORD remaining = static_cast<DWORD>((utf8.size() - offset) > 32768 ? 32768 : (utf8.size() - offset));

        DWORD written = 0;

        if (!WriteFile(output, utf8.data() + offset, remaining, &written, nullptr) || written == 0)
            return false;

        offset += written;
    }
    
    return true;
}

// Créer un fichier temporaire exclusif dans le même dossier
static bool CreateTemporaryFile(const std::wstring& output, std::wstring& temporary, HANDLE& handle)
{
    for (unsigned int attempt = 0; attempt < 100; ++attempt)
    {
        LARGE_INTEGER counter = {};
        QueryPerformanceCounter(&counter);

        temporary = output + L"." + std::to_wstring(GetCurrentProcessId()) + L"." + std::to_wstring(counter.QuadPart) + L"." + std::to_wstring(attempt) + L".tmp";

        handle = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);

        if (handle != INVALID_HANDLE_VALUE)
            return true;

        DWORD error = GetLastError();

        if (error != ERROR_FILE_EXISTS && error != ERROR_ALREADY_EXISTS)
            return false;
    }
    
    return false;
}

// Écrire intégralement les octets de la ROM
static bool WriteROM(HANDLE handle, const std::vector<u8>& bytes)
{
    size_t offset = 0;

    while (offset < bytes.size())
    {
        size_t remaining = bytes.size() - offset;

        DWORD chunk = static_cast<DWORD>(remaining > 1024 * 1024 ? 1024 * 1024 : remaining);
        DWORD written = 0;

        if (!WriteFile(handle, bytes.data() + offset, chunk, &written, nullptr) || written == 0)
            return false;

        offset += written;
    }
    return FlushFileBuffers(handle) != 0;
}

// ========================================
// Nettoyage contrôlé d'un fichier temporaire
// ========================================

static bool CleanupTemporaryFile(const std::wstring& temporary)
{
    if (DeleteFileW(temporary.c_str()))
        return true;

    DWORD error = GetLastError();

    std::cerr << "AzureASM Warning: Unable to delete temporary file" << " (Windows error " << error << ")\n";

    return false;
}

int wmain(int argc, wchar_t* argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: azureasm <file.a8s>\n";
        return 1;
    }

    std::wstring input = argv[1];
    std::wstring output = input;

    // Retirer uniquement l'extension du fichier
    std::size_t separator = output.find_last_of(L"\\/");
    std::size_t dot = output.find_last_of(L'.');

    if (dot != std::wstring::npos && (separator == std::wstring::npos || dot > separator))
    {
        output = output.substr(0, dot);
    }

    output += L".az8";

    Assembler assembler;

    // Lire le chemin source directement en UTF-16
    AssembleResult result = assembler.AssembleFileDetailed(input);

    if (!result.success)
    {
        std::cerr << "AzureASM Error\n";
        std::wcerr << L"File: " << input << L'\n';

        if (result.line != 0)
        {
            std::cerr << "Line: " << result.line << '\n';
            std::cerr << "Column: " << result.column << '\n';
        }

        std::cerr << "Error: " << result.error << '\n';

        return 1;
    }

    std::wstring temporary;
    HANDLE handle = INVALID_HANDLE_VALUE;

    if (!CreateTemporaryFile(output, temporary, handle))
    {
        std::cerr << "AzureASM Error: Unable to create temporary file\n";
        return 1;
    }

    bool written = WriteROM(handle, result.bytes);
    bool closed = CloseHandle(handle) != 0;

    if (!written || !closed)
    {
        CleanupTemporaryFile(temporary);

        std::cerr << "AzureASM Error: Unable to write ROM\n";
        return 1;
    }

    DWORD attributes = GetFileAttributesW(output.c_str());

    if (attributes != INVALID_FILE_ATTRIBUTES)
    {
        // Refuser les points de réanalyse sur la destination
        if (attributes & FILE_ATTRIBUTE_REPARSE_POINT)
        {
            CleanupTemporaryFile(temporary);

            std::cerr << "AzureASM Error: Output path is a reparse point\n";

            return 1;
        }
        
        // Refuser une destination de type répertoire
        if (attributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            CleanupTemporaryFile(temporary);

            std::cerr << "AzureASM Error: Output path is a directory\n";

            return 1;
        }

        // Le remplacement existant reste inchangé
        if (!ReplaceFileW(output.c_str(), temporary.c_str(), nullptr, REPLACEFILE_IGNORE_MERGE_ERRORS, nullptr, nullptr))
        {
            CleanupTemporaryFile(temporary);

            std::cerr << "AzureASM Error: Unable to replace ROM\n";
            return 1;
        }
    }
    else
    {
        if (!MoveFileExW(temporary.c_str(), output.c_str(), MOVEFILE_WRITE_THROUGH))
        {
            CleanupTemporaryFile(temporary);

            std::cerr << "AzureASM Error: Unable to publish ROM\n";
            return 1;
        }
    }

    // Afficher le chemin généré avec prise en charge Unicode
    if (!PrintUnicode(L"Generated: " + output + L'\n'))
        // La ROM est déjà publiée : ne pas signaler un échec d'assemblage
        std::cerr << "AzureASM Warning: Unable to display output path\n";

    return 0;
}