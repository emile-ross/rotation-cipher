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
	wchar_t *winput = GlobalLock(hmem);
	MultiByteToWideChar(CP_UTF8, 0, input, -1, winput, wsize);
	GlobalUnlock(hmem);
	OpenClipboard(NULL);
	if (SetClipboardData(CF_UNICODETEXT, hmem) == NULL)
	{
		CloseClipboard();
		GlobalFree(hmem);
		return False;
	}
	return True;
}
#endif
