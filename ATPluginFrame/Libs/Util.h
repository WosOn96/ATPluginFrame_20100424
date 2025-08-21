//
// Util - 플러그인 제작시 유용한 유틸리티 함수 모듈
//
// 필요 모듈 : 없음
//

#ifndef __UTIL_H__
#define __UTIL_H__

extern LPCTSTR g_cszATCTNR;
extern LPCTSTR g_cszATCTNR3;

// GetNativeAraltransVersion - 현재 동작중인 아랄트랜스의 버전을 찾는다.
// 리턴값 = MAKELONG(하위버전,상위버전)
// 참고 - theApp 의 m_dwAralVersion 은 실제 버전이 아니라 플러그인이 동작중인 아랄트랜스 모드 버전이므로
//        아랄트랜스 0.3이 호환성 모드로 동작시에는 m_dwAralVersion은 0.2, GetNativeAralTransVersion 은 0.3
//        으로 나타난다.
//
DWORD GetNativeAraltransVersion();

// GetModuleDirectory - 어떤 모듈의 디렉토리를 알아온다.
// 리턴값 = pszDirectory 의 길이
int GetModuleDirectory(const TCHAR *szModuleName, TCHAR *pszDirectory, int nBufSize);

// GetATDirectory - 아랄트랜스 설치 디렉토리를 알아온다.
inline int GetATDirectory(TCHAR *pszDirectory, int nBufSize)
{
	DWORD dwAralVer = GetNativeAraltransVersion();

	if ( dwAralVer == MAKELONG(0002,0000) )
		return GetModuleDirectory(g_cszATCTNR, pszDirectory, nBufSize);
	else if ( dwAralVer == MAKELONG(0003,0000) )
		return GetModuleDirectory(g_cszATCTNR3, pszDirectory, nBufSize);

	return 0;
}

// GetGameDirectory - 게임의 설치 디렉토리를 알아온다.
inline int GetGameDirectory(TCHAR *pszDirectory, int nBufSize)
{
	return GetModuleDirectory(NULL, pszDirectory, nBufSize);
}

// atoh - 16진수 문자열을 DWORD 로 바꿔준다.
DWORD atoh(const char szValue[]);
DWORD atoh(const WCHAR szValue[]);

#endif //__UTIL_H__