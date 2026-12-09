#ifdef _WIN32

#include <windows.h>


Bool copy_windows(const char *input)
{
	if (input == NULL)
		return False;

	int wsize = MultiByteToWideChar(CP_UTF8, 0, input, -1, NULL, 0);
	if (wsize == 0)
		return False;

	HGLOBAL hmem = GlobalAlloc(GMEM_MOVEABLE, (SIZE_T)wsize * sizeof(wchar_t));
	if (hmem == NULL)
		return False;

	wchar_t *winput = GlobalLock(hmem);
	/* check return value for failure */
	if (winput == NULL)
	{
		GlobalFree(hmem);
		return False;
	}

	if (MultiByteToWideChar(CP_UTF8, 0, input, -1, winput, wsize) == 0)
	{
		GlobalUnlock(hmem);
		GlobalFree(hmem);
		return False;
	}

	GlobalUnlock(hmem);
	if (!OpenClipboard(NULL))
	{
		GlobalFree(hmem);
		return False;
	}

	if (!EmptyClipboard())
	{
		CloseClipboard();
		GlobalFree(hmem);
		return False;
	}

	if (SetClipboardData(CF_UNICODETEXT, hmem) == NULL)
	{
		CloseClipboard();
		GlobalFree(hmem);
		return False;
	}

	CloseClipboard();

	return True;
}

#endif
