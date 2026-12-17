#include <windows.h>
#include <cstdio>
#include <cstdint>
#include "minhook.h"

using map_fn = int64_t(__fastcall*)(uintptr_t, void**, int, uint64_t*, void*);
static map_fn original_map = nullptr;

static int64_t __fastcall hook_inj(uintptr_t h, void** vec, int f, uint64_t* out, void* src)
{
    if (vec && vec[0] && vec[1] > vec[0])
    {
        char path[MAX_PATH];
        GetModuleFileNameA(nullptr, path, MAX_PATH);
        *strrchr(path, '\\') = 0;
        strcat_s(path, "\\tf2_dump.dll");

        if (FILE* fp = nullptr; fopen_s(&fp, path, "wb") == 0 && fp)
        {
            fwrite(vec[0], 1, (uint8_t*)vec[1] - (uint8_t*)vec[0], fp);
            fclose(fp);

            MessageBoxA(0, "saved tf2_dump.dll", "Cracked by nvk & zeyrox", MB_TOPMOST);
        }

        exit(0);

    }
    return original_map(h, vec, f, out, src);
}

auto init_meme()
{
    void* target = (void*)((uintptr_t)GetModuleHandleW(nullptr) + 0xE6E0); // sub_14000E6E0 x48\x89\x5C\x24\x00\x55\x56\x57\x41\x54\x41\x55\x41\x56\x41\x57\x48\x8D\xAC\x24\x00\x00\x00\x00\x48\x81\xEC\x00\x00\x00\x00\x48\x8B\x05\x00\x00\x00\x00\x48\x33\xC4\x48\x89\x85\x00\x00\x00\x00\x4C\x89\x4D xxxx?xxxxxxxxxxxxxxx????xxx????xxx????xxxxxx????xxx
    MH_Initialize();
    if (MH_CreateHook(target, &hook_inj, (LPVOID*)&original_map) == MH_OK)
        MH_EnableHook(target);

    return 1;
}

bool DllMain(void** dll, unsigned long nigger, void* reserved)
{
    MessageBeep(MB_ICONINFORMATION);
    return init_meme();
}