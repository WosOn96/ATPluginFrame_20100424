#include "StdAfx.h"

#include "Util.h"

#include <cctype>

LPCTSTR g_cszATCTNR = _T("ATCTNR.DLL");
LPCTSTR g_cszATCTNR3 =  _T("ATCTNR3.DLL");

DWORD GetNativeAraltransVersion()
{
	HMODULE hModule = NULL;

	hModule = GetModuleHandle(g_cszATCTNR);
	if (hModule)
		return MAKELONG(0002,0000);
	hModule = GetModuleHandle(g_cszATCTNR3);
	if (hModule)
		return MAKELONG(0003,0000);
	
	return 0;	// ¿¡·¯
}

int GetModuleDirectory(const TCHAR *szModuleName, TCHAR *pszDirectory, int nBufSize)
{
	int i;
	
	GetModuleFileName(GetModuleHandle(pszDirectory), pszDirectory, nBufSize);

	for(i=lstrlen(pszDirectory); i>=0; i--)
	{
		if (pszDirectory[i] == _T('\\'))
		{
			pszDirectory[i]=_T('\0');
			break;
		}
	}
	return i;
}

DWORD atoh(const char szValue[])
{
	DWORD dwValue = 0;

	int i, len;

	char ch;

	len = lstrlenA(szValue);

	for (i=0; i<len; i++)
	{
		if ( i == 0 && szValue[0] == '0' && ( szValue[1] == 'x' || szValue[1] == 'X') )
			i=2;

		dwValue *= 16;

		ch = toupper(szValue[i]);

		if ( ('0' <= ch) && (ch <= '9') )
			dwValue += ch - '0';
		else if ( ('A' <= ch) && (ch <= 'F') )
			dwValue += ch - 'A' + 10;
		else
			break;

	}

	return dwValue;
}

DWORD atoh(const WCHAR szValue[])
{
	DWORD dwValue = 0;

	int i, len;

	WCHAR ch;

	len = lstrlenW(szValue);

	for (i=0; i<len; i++)
	{
		if ( i == 0 && szValue[0] == L'0' && ( szValue[1] == L'x' || szValue[1] == L'X') )
			i=2;

		dwValue *= 16;

		ch = towupper(szValue[i]);

		if ( (L'0' <= ch) && (ch <= L'9') )
			dwValue += ch - L'0';
		else if ( (L'A' <= ch) && (ch <= L'F') )
			dwValue += ch - L'A' + 10;
		else
			break;

	}

	return dwValue;
}