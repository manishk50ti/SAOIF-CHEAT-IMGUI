#include "../kiero/kiero.h"
#include <Windows.h>
#include <d3d11.h>
#include <dxgi.h>

#include "../imgui/imgui.h"
#include "../imgui/backends/imgui_impl_win32.h"
#include "../imgui/backends/imgui_impl_dx11.h"

#include "game.h"
#include "features.h"

static ID3D11Device*           g_pDevice   = nullptr;
static ID3D11DeviceContext*    g_pContext  = nullptr;
static ID3D11RenderTargetView* g_pRTV      = nullptr;
static HWND                    g_hWnd      = nullptr;
static WNDPROC                 g_oWndProc  = nullptr;
static bool                    g_ImGuiInit = false;

typedef long(__stdcall* Present_t)(IDXGISwapChain*, UINT, UINT);
static Present_t oPresent = nullptr;

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

static LRESULT CALLBACK hkWndProc(HWND hWnd, UINT uMsg, UINT wParam, LPARAM lParam) {
    if (uMsg == WM_KEYDOWN && wParam == VK_INSERT) {
        Features::Get().m_bMenuOpen = !Features::Get().m_bMenuOpen;
        return TRUE;
    }
    if (Features::Get().m_bMenuOpen) {
        ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);
        switch (uMsg) {
        case WM_LBUTTONDOWN: case WM_LBUTTONUP:
        case WM_RBUTTONDOWN: case WM_RBUTTONUP:
        case WM_MBUTTONDOWN: case WM_MBUTTONUP:
        case WM_MOUSEWHEEL:  case WM_MOUSEMOVE:
        case WM_KEYDOWN:     case WM_KEYUP:
        case WM_CHAR:
            return TRUE;
        }
    }
    return CallWindowProcA(g_oWndProc, hWnd, uMsg, wParam, lParam);
}

static void InitImGui(IDXGISwapChain* pSwapChain) {
    if (FAILED(pSwapChain->GetDevice(__uuidof(ID3D11Device), (void**)&g_pDevice)))
        return;
    g_pDevice->GetImmediateContext(&g_pContext);

    DXGI_SWAP_CHAIN_DESC sd{};
    pSwapChain->GetDesc(&sd);
    g_hWnd = sd.OutputWindow;

    ID3D11Texture2D* pBB = nullptr;
    if (SUCCEEDED(pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&pBB))) {
        g_pDevice->CreateRenderTargetView(pBB, nullptr, &g_pRTV);
        pBB->Release();
    }

    g_oWndProc = (WNDPROC)SetWindowLongPtrA(g_hWnd, GWLP_WNDPROC, (LONG_PTR)hkWndProc);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.IniFilename  = nullptr;

    ImGui::StyleColorsDark();
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding    = 8.0f;
    s.FrameRounding     = 6.0f;
    s.TabRounding       = 6.0f;
    s.GrabRounding      = 6.0f;
    s.ScrollbarRounding = 6.0f;
    s.WindowBorderSize  = 1.0f;
    s.FrameBorderSize   = 0.0f;
    s.PopupBorderSize   = 1.0f;
    s.WindowPadding     = ImVec2(10, 10);
    s.FramePadding      = ImVec2(6, 4);
    s.ItemSpacing       = ImVec2(8, 6);
    s.ItemInnerSpacing  = ImVec2(6, 4);
    s.ScrollbarSize     = 12.0f;
    s.GrabMinSize       = 8.0f;
    s.IndentSpacing     = 20.0f;
    s.ChildRounding     = 6.0f;
    s.PopupRounding     = 6.0f;

    ImFontConfig fontCfg;
    fontCfg.FontDataOwnedByAtlas = false;
    fontCfg.RasterizerMultiply   = 1.2f;
    fontCfg.OversampleH = 3;
    fontCfg.OversampleV = 2;
    fontCfg.PixelSnapH  = false;
    io.Fonts->AddFontDefault(&fontCfg);

    ImGui_ImplWin32_Init(g_hWnd);
    ImGui_ImplDX11_Init(g_pDevice, g_pContext);
    g_ImGuiInit = true;
}

long __stdcall hkPresent11(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags) {
    static bool gameInited = false;
    if (!gameInited) { Game::Init(); gameInited = true; }
    if (!g_ImGuiInit) InitImGui(pSwapChain);

    Features::Get().ApplyAll();

    bool menuOpen = Features::Get().m_bMenuOpen;
    ImGui::GetIO().MouseDrawCursor = menuOpen;
    if (menuOpen) {
        while (ShowCursor(FALSE) >= 0);
    } else {
        ShowCursor(TRUE);
    }

    if (g_ImGuiInit) {
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
        RenderImGui();
        ImGui::Render();
        g_pContext->OMSetRenderTargets(1, &g_pRTV, nullptr);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    }
    return oPresent(pSwapChain, SyncInterval, Flags);
}

static void Cleanup() {
    if (g_ImGuiInit) {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        g_ImGuiInit = false;
    }
    if (g_oWndProc && g_hWnd)
        SetWindowLongPtrA(g_hWnd, GWLP_WNDPROC, (LONG_PTR)g_oWndProc);
    if (g_pRTV)     { g_pRTV->Release();     g_pRTV    = nullptr; }
    if (g_pContext) { g_pContext->Release();  g_pContext= nullptr; }
    if (g_pDevice)  { g_pDevice->Release();   g_pDevice = nullptr; }
    kiero::shutdown();
}

DWORD WINAPI MainThread(LPVOID) {
    while (!GetModuleHandleA("GameAssembly.dll")) Sleep(200);

    for (int t = 0; t < 10; ++t) {
        if (kiero::init(kiero::RenderType::D3D11) == kiero::Status::Success) {
            if (kiero::bind(8, (void**)&oPresent, hkPresent11) == kiero::Status::Success) {
                while (true) Sleep(1000);
            }
        }
        Sleep(1000);
    }
    Cleanup();
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE hInst, DWORD reason, LPVOID) {
    DisableThreadLibraryCalls(hInst);
    if (reason == DLL_PROCESS_ATTACH)
        CreateThread(nullptr, 0, MainThread, nullptr, 0, nullptr);
    else if (reason == DLL_PROCESS_DETACH)
        Cleanup();
    return TRUE;
}
