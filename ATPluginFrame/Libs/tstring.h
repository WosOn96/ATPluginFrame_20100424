//
// TSTRING - UNICODE/MBCS 용 string 및 문자열 변환 모듈
//
// 필요 모듈 : 없음
//

#ifndef __TSTRING_H__
#define __TSTRING_H__

#include <tchar.h>
#include <string>

using std::string;
using std::wstring;

// tstring - string/wstring 공용 string

#ifdef _UNICODE
typedef wstring tstring;
#else
typedef string tstring;
#endif



wstring MakeWString(const char *pszString);
WCHAR MakeWChar(const char *pch);
inline char MakeChar (const char *pch) { return *pch; }

// MakeTString - MBCS string -> tstring 변환 함수
// MakeTChar - MBCS char -> TCHAR 변환 함수
#ifdef _UNICODE
#define MakeTString(str) MakeWString(str)
#define MakeTChar(pch) MakeWChar(pch)
#else
#define MakeTString(str) (str)
#define MakeTChar(pch) MakeChar(pch)
#endif

// MyWideCharToMultiByte - from ATCode.cpp for ATCode plugin
int MyWideCharToMultiByte(
						  UINT CodePage, 
						  DWORD dwFlags, 
						  LPCWSTR lpWideCharStr, 
						  int cchWideChar, 
						  LPSTR lpMultiByteStr, 
						  int cbMultiByte, 
						  LPCSTR lpDefaultChar, 
						  LPBOOL lpUsedDefaultChar 
						  );

// MyMultiByteToWideChar - from ATCode.cpp for ATCode plugin
int MyMultiByteToWideChar(
						  UINT CodePage, 
						  DWORD dwFlags, 
						  LPCSTR lpMultiByteStr, 
						  int cbMultiByte, 
						  LPWSTR lpWideCharStr, 
						  int cchWideChar 
						  );

// Kor2Wide - 한글일 경우 간단하게 MultiByteToWideChar 사용하기 위한 인라인 함수
inline int Kor2Wide(LPCSTR lpKor, LPWSTR lpWide, int nWideSize=4096)
{
	return MyMultiByteToWideChar(949, 0, lpKor, -1, lpWide, nWideSize);
}

// Wide2Kor - 한글일 경우 간단하게 WideCharToMultiByte 사용하기 위한 인라인 함수
inline int Wide2Kor(LPCWSTR lpWide, LPSTR lpKor, int nKorSize=4096)
{
	return MyWideCharToMultiByte(949, NULL, lpWide, -1, lpKor, nKorSize, NULL, NULL);
}

// Jpn2Wide - 일본어(Shift-JIS)일 경우 간단하게 MultiByteToWideChar 사용하기 위한 인라인 함수
inline int Jpn2Wide(LPCSTR lpJpn, LPWSTR lpWide, int nWideSize=4096)
{
	return MyMultiByteToWideChar(932, 0, lpJpn, -1, lpWide, nWideSize);
}

// Wide2Jpn - 일본어(Shift-JIS)일 경우 간단하게 WideCharToMultiByte 사용하기 위한 인라인 함수
inline int Wide2Jpn(LPCWSTR lpWide, LPSTR lpJpn, int nJpnSize=4096)
{
	return MyWideCharToMultiByte(932, NULL, lpWide, -1, lpJpn, nJpnSize, NULL, NULL);
}

#endif // __TSTRING_H__
