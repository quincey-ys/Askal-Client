// C++, file: win32_gui.cpp, runtime: Windows 10/11, target: native Win32 overlay preview.
#define NOMINMAX
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <windowsx.h>

#include "askal/catalog.hpp"
#include "askal/config_store.hpp"

#include <algorithm>
#include <array>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace {
constexpr wchar_t k_window_class[] = L"AskalBedrockClickGui";
constexpr int k_margin = 12;
constexpr int k_top = 58;
constexpr int k_gap = 8;
constexpr int k_header_height = 34;
constexpr int k_row_height = 23;

askal::ModuleRegistry g_registry;
std::filesystem::path g_config_path;
std::wstring g_expanded_id;
bool g_waiting_for_key = false;
int g_drag_panel = -1;
POINT g_drag_offset{};
std::array<POINT, 7> g_panel_positions{};
HFONT g_title_font = nullptr;
HFONT g_body_font = nullptr;
HFONT g_small_font = nullptr;

constexpr std::array<askal::Category, 7> k_categories{
    askal::Category::combat, askal::Category::visual, askal::Category::movement,
    askal::Category::player, askal::Category::world, askal::Category::misc,
    askal::Category::gui
};

std::wstring widen(std::string_view text) {
    if (text.empty()) return {};
    const int count = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
    if (count <= 0) return {};
    std::wstring result(static_cast<std::size_t>(count), L'\\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), result.data(), count);
    return result;
}

std::vector<const askal::ModuleState*> modules_for(askal::Category category) {
    std::vector<const askal::ModuleState*> result;
    for (const auto& module : g_registry.all()) {
        if (module.definition.category == category) result.push_back(&module);
    }
    return result;
}

int panel_width(HWND window) {
    RECT client{};
    GetClientRect(window, &client);
    const int width = client.right - client.left;
    return std::max(130, (width - 2 * k_margin - 6 * k_gap) / 7);
}

void save_config() {
    const auto result = askal::ConfigStore::save(g_config_path, g_registry);
    if (!result) {
        const auto message = widen("Could not save config: " + result.error);
        MessageBoxW(nullptr, message.c_str(), L"Askal Client", MB_OK | MB_ICONWARNING);
    }
}

void draw_text(HDC dc, const std::wstring& text, RECT area, HFONT font,
               COLORREF color, UINT format = DT_LEFT | DT_VCENTER | DT_SINGLELINE) {
    const auto previous_font = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    DrawTextW(dc, text.c_str(), static_cast<int>(text.size()), &area, format);
    SelectObject(dc, previous_font);
}

void fill_round_rect(HDC dc, const RECT& rect, COLORREF color, COLORREF border) {
    HBRUSH brush = CreateSolidBrush(color);
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    const auto old_brush = SelectObject(dc, brush);
    const auto old_pen = SelectObject(dc, pen);
    RoundRect(dc, rect.left, rect.top, rect.right, rect.bottom, 12, 12);
    SelectObject(dc, old_brush);
    SelectObject(dc, old_pen);
    DeleteObject(brush);
    DeleteObject(pen);
}

int expanded_row_height(const askal::ModuleState& module) {
    return widen(module.definition.id) == g_expanded_id ? 28 : 0;
}

void draw_panel(HDC dc, HWND window, std::size_t panel_index) {
    const auto category = k_categories[panel_index];
    const auto modules = modules_for(category);
    const int width = panel_width(window);
    const int x = g_panel_positions[panel_index].x;
    const int y = g_panel_positions[panel_index].y;
    int panel_height = k_header_height + 8;
    for (const auto* module : modules) panel_height += k_row_height + expanded_row_height(*module);
    panel_height = std::min(panel_height, std::max(160, GetSystemMetrics(SM_CYSCREEN) - 18));
    const RECT panel{x, y, x + width, y + panel_height};
    fill_round_rect(dc, panel, RGB(10, 15, 23), RGB(43, 57, 70));

    RECT header{x + 5, y + 3, x + width - 5, y + k_header_height};
    draw_text(dc, widen(askal::category_name(category)), header, g_title_font, RGB(226, 234, 241),
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    int row_y = y + k_header_height;
    for (const auto* module : modules) {
        const auto id = widen(module->definition.id);
        RECT row{x + 7, row_y, x + width - 7, row_y + k_row_height};
        if (module->enabled) {
            HBRUSH active_brush = CreateSolidBrush(RGB(21, 44, 55));
            FillRect(dc, &row, active_brush);
            DeleteObject(active_brush);
        }
        draw_text(dc, widen(module->definition.name),
                  RECT{row.left + 7, row.top, row.right - 28, row.bottom},
                  g_body_font, module->enabled ? RGB(104, 222, 237) : RGB(185, 194, 204));
        draw_text(dc, id == g_expanded_id ? L"−" : L"+",
                  RECT{row.right - 23, row.top, row.right - 3, row.bottom},
                  g_body_font, RGB(217, 226, 234), DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        row_y += k_row_height;

        if (id == g_expanded_id) {
            RECT setting{x + 11, row_y, x + width - 11, row_y + 26};
            HBRUSH setting_brush = CreateSolidBrush(RGB(23, 31, 41));
            FillRect(dc, &setting, setting_brush);
            DeleteObject(setting_brush);
            const wchar_t* label = g_waiting_for_key
                ? L"Press a key to bind (Esc cancels)"
                : L"Click to set keybind  |  0 = unbound";
            draw_text(dc, label, RECT{setting.left + 5, setting.top, setting.right - 3, setting.bottom},
                      g_small_font, RGB(153, 176, 190));
            row_y += 28;
        }
    }
}

void paint_window(HWND window) {
    PAINTSTRUCT paint{};
    HDC dc = BeginPaint(window, &paint);
    RECT client{};
    GetClientRect(window, &client);
    HBRUSH background = CreateSolidBrush(RGB(9, 13, 19));
    FillRect(dc, &client, background);
    DeleteObject(background);

    draw_text(dc, L"ASKAL CLIENT", RECT{14, 9, 260, 38}, g_title_font, RGB(103, 220, 237));
    draw_text(dc, L"BEDROCK  /  MODULE CATALOG PREVIEW",
              RECT{260, 10, 650, 36}, g_small_font, RGB(137, 154, 169));
    draw_text(dc, L"Drag category headers  |  Click a module to toggle  |  + to edit its keybind",
              RECT{14, 35, client.right - 14, 55}, g_small_font, RGB(129, 145, 159));

    for (std::size_t i = 0; i < k_categories.size(); ++i) draw_panel(dc, window, i);
    EndPaint(window, &paint);
}

bool hit_test_panel_row(HWND window, int mouse_x, int mouse_y) {
    const int width = panel_width(window);
    for (std::size_t panel_index = 0; panel_index < k_categories.size(); ++panel_index) {
        const int x = g_panel_positions[panel_index].x;
        const int y = g_panel_positions[panel_index].y;
        const auto modules = modules_for(k_categories[panel_index]);
        if (mouse_x < x || mouse_x >= x + width || mouse_y < y || mouse_y > y + 900) continue;
        if (mouse_y >= y && mouse_y < y + k_header_height) {
            g_drag_panel = static_cast<int>(panel_index);
            g_drag_offset = POINT{mouse_x - x, mouse_y - y};
            SetCapture(window);
            return true;
        }
        int row_y = y + k_header_height;
        for (const auto* module : modules) {
            const auto id = widen(module->definition.id);
            if (mouse_y >= row_y && mouse_y < row_y + k_row_height) {
                if (mouse_x >= x + width - 34) {
                    if (g_expanded_id == id) {
                        g_expanded_id.clear();
                        g_waiting_for_key = false;
                    } else {
                        g_expanded_id = id;
                        g_waiting_for_key = false;
                    }
                } else {
                    const auto result = g_registry.toggle(module->definition.id);
                    if (!result) MessageBoxW(window, widen(result.error).c_str(), L"Askal Client", MB_OK | MB_ICONWARNING);
                    save_config();
                }
                InvalidateRect(window, nullptr, FALSE);
                return true;
            }
            row_y += k_row_height;
            if (id == g_expanded_id) {
                if (mouse_y >= row_y && mouse_y < row_y + 26) {
                    g_waiting_for_key = true;
                    InvalidateRect(window, nullptr, FALSE);
                    return true;
                }
                row_y += 28;
            }
        }
    }
    return false;
}

LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_CREATE:
        g_title_font = CreateFontW(19, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                   DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                   CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        g_body_font = CreateFontW(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                  CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        g_small_font = CreateFontW(11, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                   DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                   CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        return 0;
    case WM_PAINT:
        paint_window(window);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_LBUTTONDOWN:
        hit_test_panel_row(window, GET_X_LPARAM(lparam), GET_Y_LPARAM(lparam));
        return 0;
    case WM_MOUSEMOVE:
        if (g_drag_panel >= 0 && (wparam & MK_LBUTTON) != 0) {
            auto& position = g_panel_positions[static_cast<std::size_t>(g_drag_panel)];
            position.x = GET_X_LPARAM(lparam) - g_drag_offset.x;
            position.y = std::max(8, GET_Y_LPARAM(lparam) - g_drag_offset.y);
            InvalidateRect(window, nullptr, FALSE);
        }
        return 0;
    case WM_LBUTTONUP:
        if (g_drag_panel >= 0) {
            g_drag_panel = -1;
            ReleaseCapture();
        }
        return 0;
    case WM_KEYDOWN:
        if (g_waiting_for_key && !g_expanded_id.empty()) {
            if (wparam == VK_ESCAPE) {
                g_waiting_for_key = false;
            } else {
                std::string id;
                id.reserve(g_expanded_id.size());
                for (const wchar_t ch : g_expanded_id) id.push_back(static_cast<char>(ch));
                const auto result = g_registry.set_keybind(id, static_cast<int>(wparam));
                if (result) save_config();
                g_waiting_for_key = false;
            }
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }
        if (wparam == VK_ESCAPE) {
            DestroyWindow(window);
            return 0;
        }
        for (const auto& module : g_registry.all()) {
            if (module.keybind > 0 && module.keybind == static_cast<int>(wparam)) {
                (void)g_registry.toggle(module.definition.id);
                save_config();
            }
        }
        InvalidateRect(window, nullptr, FALSE);
        return 0;
    case WM_DESTROY:
        if (g_title_font) DeleteObject(g_title_font);
        if (g_body_font) DeleteObject(g_body_font);
        if (g_small_font) DeleteObject(g_small_font);
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(window, message, wparam, lparam);
    }
}
} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    g_registry = askal::make_default_registry();
    g_config_path = std::filesystem::current_path() / "askal-config.json";
    if (std::filesystem::exists(g_config_path)) {
        const auto loaded = askal::ConfigStore::load(g_config_path, g_registry);
        if (!loaded) MessageBoxW(nullptr, widen(loaded.error).c_str(), L"Askal Client", MB_OK | MB_ICONWARNING);
    }

    const int screen_width = GetSystemMetrics(SM_CXSCREEN);
    const int screen_height = GetSystemMetrics(SM_CYSCREEN);
    const int width = std::max(130, (screen_width - 2 * k_margin - 6 * k_gap) / 7);
    for (std::size_t i = 0; i < g_panel_positions.size(); ++i)
        g_panel_positions[i] = POINT{k_margin + static_cast<int>(i) * (width + k_gap), k_top};

    WNDCLASSEXW window_class{};
    window_class.cbSize = sizeof(window_class);
    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = instance;
    window_class.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    window_class.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    window_class.lpszClassName = k_window_class;
    if (!RegisterClassExW(&window_class)) return 1;

    HWND window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                                  k_window_class, L"Askal Client", WS_POPUP,
                                  0, 0, screen_width, screen_height,
                                  nullptr, nullptr, instance, nullptr);
    if (!window) return 1;
    SetLayeredWindowAttributes(window, 0, 242, LWA_ALPHA);
    ShowWindow(window, SW_SHOW);
    UpdateWindow(window);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}
