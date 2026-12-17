#include <iostream>
#include <string>
#include <windows.h>
#include <commctrl.h>
#pragma comment(lib, "comctl32.lib")

class Window {
public:
	Window(int width, int height, std::string title)
		: width(width), height(height), title(std::move(title))
	{
		HINSTANCE hInst = GetModuleHandleA(nullptr);
		const char* className = "MyMultiWindowClass";

		static bool isRegistered = false;
		if (!isRegistered) {
			WNDCLASSEXA wc = { 0 };
			wc.cbSize = sizeof(wc);
			wc.lpfnWndProc = DefWindowProcA;
			wc.lpszClassName = className;
			wc.hInstance = hInst;
			wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
			wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);

			if (RegisterClassExA(&wc)) {
				isRegistered = true;
			}
		}

		hwnd = CreateWindowExA(
			0, className, this->title.c_str(),
			WS_OVERLAPPEDWINDOW | WS_VISIBLE,
			CW_USEDEFAULT, CW_USEDEFAULT, this->width, this->height,
			nullptr, nullptr, hInst, nullptr
		);

		if (hwnd) {
			SetWindowSubclass(hwnd, &Window::SubclassProc, 1, reinterpret_cast<DWORD_PTR>(this));
		}
	}

	bool isOpen() const { return hwnd != nullptr; }

	static void pollEvents() {
		MSG msg;
		while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessageA(&msg);
		}
	}

	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;
	Window(Window&& other) noexcept :
		width(other.width), height(other.height), hwnd(other.hwnd), title(std::move(other.title))
	{
		other.hwnd = nullptr;
		if (hwnd) {
			SetWindowSubclass(hwnd, &Window::SubclassProc, 1, reinterpret_cast<DWORD_PTR>(this));
		}
	}
	Window& operator=(Window&& other) noexcept {

		if (this != &other) {
			if (hwnd) {
				DestroyWindow(hwnd);
			}

			width = other.width;
			height = other.height;
			title = std::move(other.title);
			hwnd = other.hwnd;

			other.hwnd = nullptr;
			if (hwnd) {
				SetWindowSubclass(hwnd, &Window::SubclassProc, 1, reinterpret_cast<DWORD_PTR>(this));
			}
		}

		return *this;
	}

	~Window() {
		if (hwnd) {
			DestroyWindow(hwnd);
		}
	}

private:
	int width, height;
	HWND hwnd = nullptr;
	std::string title;

	static LRESULT CALLBACK SubclassProc(
		HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
		UINT_PTR uIdSubclass, DWORD_PTR dwRefData)
	{
		auto* self = reinterpret_cast<Window*>(dwRefData);
		if (msg == WM_NCDESTROY) {
			RemoveWindowSubclass(hwnd, &Window::SubclassProc, uIdSubclass);
		}
		return self ? self->handleMessage(hwnd, msg, wp, lp) : DefSubclassProc(hwnd, msg, wp, lp);
	}

	LRESULT handleMessage(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
		switch (msg) {
		case WM_DESTROY:
			this->hwnd = nullptr;
			return 0;
		}
		return DefSubclassProc(hwnd, msg, wp, lp);
	}
};



int main()
{
	return 0;
}
