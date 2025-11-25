#include "wtaPoint.hpp"

constexpr auto DEPTH(5u);

void DrawMenger(HDC hdc, const wta::iPoint_t& pt, LONG size, UINT depth)
{
	if(depth)
	{
		constexpr auto parts(3l);
		const auto newSize(size / parts);

		for(LONG dx{}; dx < parts; ++dx)
		{
			for(LONG dy{}; dy < parts; ++dy)
			{
				if(dx == 1 && dy == 1)
				{
					continue;
				}

				const wta::iPoint_t pa(dx, dy);
				const auto pb(pa * newSize);
				const auto pc(pb + pt);
				DrawMenger(hdc, pc, newSize, depth - 1);
			}
		}
	}
	else
	{
		const auto pa(pt + size);
		Rectangle(hdc, pt.getx(), pt.gety(), pa.getx(), pa.gety());
	}
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	LRESULT ret{};
	static RECT rc{};

	switch(msg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:
		if(wParam == VK_ESCAPE)
		{
			PostMessageW(hwnd, WM_CLOSE, wParam, lParam);
		}
		break;

	case WM_PAINT:
	{
		PAINTSTRUCT ps{};
		auto hdc(BeginPaint(hwnd, &ps));

		auto brush(static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
		FillRect(hdc, &rc, brush);

		SetBkMode(hdc, TRANSPARENT);
		auto hPen(CreatePen(PS_SOLID, 1, wta::WHITE));
		auto hOldPen(SelectObject(hdc, hPen));

		const wta::iPoint_t LeftTop(rc.left, rc.top);
		const wta::iPoint_t RightBottom(rc.right, rc.bottom);
		const auto dimensions(RightBottom - LeftTop);
		const auto size(dimensions.min());
		auto start(dimensions - size);
		start /= 2;

		DrawMenger(hdc, start, size, DEPTH);

		SelectObject(hdc, hOldPen);
		DeleteObject(hPen);
		EndPaint(hwnd, &ps);
		break;
	}

	case WM_SIZE:
		GetClientRect(hwnd, &rc);
		InvalidateRect(hwnd, nullptr, TRUE);
		break;

	default:
		ret = DefWindowProcW(hwnd, msg, wParam, lParam);
	}

	return ret;
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
	const WNDCLASSEXW wc
	{
		.cbSize{sizeof(WNDCLASSEXW)},
		.style{CS_HREDRAW | CS_VREDRAW},
		.lpfnWndProc{WindowProc},
		.cbClsExtra{},
		.cbWndExtra{},
		.hInstance{hInstance},
		.hIcon{LoadIconW(nullptr, IDI_APPLICATION)},
		.hCursor{LoadCursorW(nullptr, IDC_ARROW)},
		.hbrBackground{static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH))},
		.lpszMenuName{nullptr},
		.lpszClassName{L"MengerSpongeClass"},
		.hIconSm{}
	};

	if(!RegisterClassExW(&wc))
	{
		return EXIT_FAILURE;
	}

	const wta::iPoint_t dimensions(800);
	auto hwnd(CreateWindowExW(0, wc.lpszClassName, L"Menger Sponge", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
		dimensions.getx(), dimensions.gety(), nullptr, nullptr, hInstance, nullptr));

	if(!hwnd)
	{
		return EXIT_FAILURE;
	}

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	MSG msg{};

	while(GetMessageW(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}

	return static_cast<int>(msg.wParam);
}
