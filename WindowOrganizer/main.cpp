#include <iostream>
#include <vector>
#include <string>

#ifdef _WIN32   // check if the Operating system is windows
#include <windows.h>

#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")

using namespace std;


struct WindowConfig {
    wstring partialName;
    int x, y, w, h;
};

struct SearchData {
    wstring target;
    HWND result;
};


BOOL CALLBACK EnumProc(HWND hwnd, LPARAM lParam) {
    SearchData* data = (SearchData*)lParam;
    wchar_t title[256];
    GetWindowTextW(hwnd, title, 256);
    wstring currentTitle(title);

    if (currentTitle.find(data->target) != wstring::npos) {
        data->result = hwnd;
        return FALSE;
    }
    return TRUE;
}


HWND FindMyWindow(wstring part) {
    SearchData data = {part, NULL};
    EnumWindows(EnumProc, (LPARAM)&data);
    return data.result;
}


void OrganizeWorkspace(const vector<WindowConfig>& layout) {
    for (const auto& config : layout) {
        HWND hwnd = FindMyWindow(config.partialName);
        if (hwnd) {
            MoveWindow(hwnd, config.x, config.y, config.w, config.h, TRUE);
        }
    }
}


int main() {

    // Here you can modify as you need, you can delete a line if you don't need one of the windows, or add a line if you need a window.
    // Example if you need to add "Chrome" in the Third Line:
    //{L"Steam", 1920, -778, 1080, 936},
    //{L"Chrome", 1920, -778, 1080, 936},
    //{L"Discord", 1920, -778, 1080, 936},
    vector<WindowConfig> myLayout = {
        {L"Steam", 1920, -753, 1080, 929},
        {L"Settings", 1920, -753, 1080, 929},
        {L"Discord", 1920, -753, 1080, 929},
        {L"Obsidian", 1920, -753, 1080, 929},
        {L"Telegram", 1913, 158, 1094, 929},
        {L"Spotify", 1920, 176, 1080, 930},
        {L"Brave", 1920, 176, 1080, 930},
        {L"Helium", 1920, 176, 1080, 930},
        {L"Opera", 1920, 176, 1080, 930},
        {L"Microsoft Store", 1920, 176, 1080, 930},
        {L"Wallpaper", 1920, 176, 1080, 930},
        {L"File Explorer", 1920, 176, 1080, 930},
        {L"Free Download Manager", 1920, 176, 1080, 930}
    };


    // Here you can change the Hotkey to anything you need, check the "<windows.h>" documentation for the specific Virtual-Key codes (VK codes) you want to use. 
    if (!RegisterHotKey(NULL, 1, MOD_ALT, VK_F11)) {
        return 1;
    }

    MSG msg = {0};

    while (GetMessage(&msg, NULL, 0, 0)) {
        if (msg.message == WM_HOTKEY) {
            if (msg.wParam == 1) {
                OrganizeWorkspace(myLayout);
            }
        }
    }

    return 0;
}

#else

int main() {
	std::cerr << "This program works on Windows only.\n";
	return 1;
}

#endif
