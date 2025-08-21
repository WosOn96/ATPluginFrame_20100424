//
// ATOptionParser - 간단한 옵션 문자열 인식 모듈
//
// 필요 모듈 : tstring
//

#ifndef __ATOPTIONPARSER_H__
#define __ATOPTIONPARSER_H__

#pragma warning (disable: 4786)

#include "../ATPluginFrame.h"
#include "tstring.h"
#include <vector>

using std::vector;


// 옵션 구조체
typedef struct _tagATOPTION_PAIR {
	tstring strKey;	// 옵션 키
	tstring strValue;	// 옵션 값
} ATOPTION_PAIR, *PATOPTION_PAIR;

// 옵션 모음
typedef vector<ATOPTION_PAIR> ATOPTION_ARRAY;	

// GetATOptionsFromOptionString - 옵션 문자열을 파싱해서 ATOPTION_ARRAY 에 저장한다.
void GetATOptionsFromOptionString(LPCSTR pszOption, ATOPTION_ARRAY &aOptions);
void GetATOptionsFromOptionString(LPCWSTR pszOption, ATOPTION_ARRAY &aOptions);
inline void GetATOptionsFromOptionString(CATPluginFrameApp::OPTION_STRING &sOptionString, ATOPTION_ARRAY &aOptions)
{
	if (sOptionString.bIsUnicode)
		GetATOptionsFromOptionString(sOptionString.pwszUnicode, aOptions);
	else
		GetATOptionsFromOptionString(sOptionString.pszAnsi, aOptions);
}


// GetOptionStringFromATOptions - ATOPTION_ARRAY 를 가지고 옵션 문자열로 바꿔준다.
void GetOptionStringFromATOptions(const ATOPTION_ARRAY &aOptions, LPSTR pszOption, int nMaxOptionLength = 4096);
void GetOptionStringFromATOptions(const ATOPTION_ARRAY &aOptions, LPWSTR pszOption, int nMaxOptionLength = 4096);
inline void GetOptionStringFromATOptions(const ATOPTION_ARRAY &aOptions, CATPluginFrameApp::OPTION_STRING &sOptionString, int nMaxOptionLength = 4096)
{
	if (sOptionString.bIsUnicode)
		GetOptionStringFromATOptions(aOptions, sOptionString.pwszUnicode, nMaxOptionLength);
	else
		GetOptionStringFromATOptions(aOptions, sOptionString.pszAnsi, nMaxOptionLength);
}


#endif //__ATOPTIONPARSER_H__