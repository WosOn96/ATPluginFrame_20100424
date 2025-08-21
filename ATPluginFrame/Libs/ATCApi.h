//
// ATCApi - 아랄트랜스 컨테이너 제공 API 를 사용하기 위한 모듈
//
// 필요 모듈 : tstring
//

#ifndef __ATCAPI_H__
#define __ATCAPI_H__

namespace NS_ARALTRANS_0_2
{
#include "../DefATContainer.h"
}

namespace NS_ARALTRANS_0_3
{
#include "../DefStruct.h"
}

#if defined(USE_ARALTRANS_0_2) && !defined(USE_ARALTRANS_0_3)
using NS_ARALTRANS_0_2::REGISTER_ENTRY;
using NS_ARALTRANS_0_2::PROC_HookCallback;

#else
// 현재로서는 0.2나 0.3이나 세팅이 동일하므로 일단 이렇게 사용
// 차후에 세팅이 바뀌면 그때는 자체포맷을 사용하거나 해야 할 듯.
using NS_ARALTRANS_0_3::REGISTER_ENTRY;
using NS_ARALTRANS_0_3::PROC_HookCallback;

#endif // defined(USE_ARALTRANS_0_2) && !defined(USE_ARALTRANS_0_3)

//
//	IATCApi_LL : 로우레벨 아랄트랜스 컨테이너 API 인터페이스
//
class IATCApi_LL {
	public:
		// 초기화 루틴
		virtual BOOL Init() = NULL;
		// 제대로 초기화 되었는지를 알아온다. 실제 호출시 확인하지 않으므로 미리 확인할 것.
		virtual BOOL IsValid() = NULL;

		// 특정 DLL 함수를 후킹한다.
		virtual BOOL HookWin32Api(LPCWSTR cszDllName, LPCWSTR cszFuncName, LPVOID pfnNew, int nPriority = 5) = NULL;
		// 특정 DLL 함수의 후킹을 종료한다.
		virtual BOOL UnhookWin32Api(LPCWSTR cszDllName, LPCWSTR cszFuncName, LPVOID pfnNew) = NULL;
		// 후킹된 DLL함수의 원래 포인터를 가져온다.
		virtual LPVOID GetOrigWin32Api(LPCWSTR cszDllName, LPCWSTR cszFuncName) = NULL;

		// 코드의 특정지점을 후킹한다.
		virtual BOOL HookCodePoint(LPVOID pCodePoint, PROC_HookCallback procCallback, int nPriority = 5) = NULL;
		// 코드의 특정지점의 후킹을 종료한다.
		virtual BOOL UnhookCodePoint(LPVOID pCodePoint, PROC_HookCallback procCallback) = NULL;

		// 번역 컨텍스트를 생성한다.
		virtual BOOL CreateTransCtx(LPCWSTR cwszContextName) = NULL;
		// 번역 컨텍스트를 삭제한다.
		virtual BOOL DeleteTransCtx(LPCWSTR cwszContextName) = NULL;
		// 문자열을 번역한다.
		virtual BOOL TranslateUsingCtx(LPCWSTR cwszContextName, LPVOID pSrcData, int nSrcDataLen, LPVOID pTarBuf, int nTarBufLen) = NULL;

		// AppLocale 이 로드되었는지를 알아온다.
		virtual BOOL IsAppLocaleLoaded() = NULL;

		// 후킹된 프로세스의 모든 쓰레드를 정지
		virtual BOOL SuspendAllThread() = NULL;
		// 정지된 모든 쓰레드를 재개
		virtual BOOL ResumeAllThread() = NULL;
		// 모든 쓰레드가 정지했는지 확인
		virtual BOOL IsAllThreadSuspended() = NULL;

};

// 아랄트랜스 통합 CATCApi_LL
// CATCApi_LL : 아랄 트랜스 컨테이너 제공 API
//              아랄트랜스 버전에 따라 맞는 CATCApi_LL 인스턴스를 사용한다.

class CATCApi_LL : public IATCApi_LL {
	protected:
		IATCApi_LL *m_pATCApi_LL;

	public:
		CATCApi_LL() : m_pATCApi_LL(NULL) {}
		~CATCApi_LL() { delete m_pATCApi_LL; }
		virtual BOOL Init();	// 초기화 루틴
		virtual BOOL IsValid() 	// 제대로 초기화 되었는지를 알아온다. 실제 호출시 확인하지 않으므로 미리 확인할 것.
			{ return (m_pATCApi_LL)?m_pATCApi_LL->IsValid():FALSE; }
		
		
		virtual BOOL HookWin32Api(LPCWSTR cszDllName, LPCWSTR cszFuncName, LPVOID pfnNew, int nPriority) // 특정 DLL 함수를 후킹한다.
			{ return m_pATCApi_LL->HookWin32Api(cszDllName, cszFuncName, pfnNew, nPriority); }
		virtual BOOL UnhookWin32Api(LPCWSTR cszDllName, LPCWSTR cszFuncName, LPVOID pfnNew) // 특정 DLL 함수의 후킹을 종료한다.
			{ return m_pATCApi_LL->UnhookWin32Api(cszDllName, cszFuncName, pfnNew); }
		virtual LPVOID GetOrigWin32Api(LPCWSTR cszDllName, LPCWSTR cszFuncName) // 후킹된 DLL함수의 원래 포인터를 가져온다.
			{ return m_pATCApi_LL->GetOrigWin32Api(cszDllName, cszFuncName); }

		virtual BOOL HookCodePoint(LPVOID pCodePoint, PROC_HookCallback procCallback, int nPriority) // 코드의 특정지점을 후킹한다.
			{ return m_pATCApi_LL->HookCodePoint(pCodePoint, procCallback, nPriority); }
		virtual BOOL UnhookCodePoint(LPVOID pCodePoint, PROC_HookCallback procCallback) // 특정지점의 후킹을 종료한다.
			{ return m_pATCApi_LL->UnhookCodePoint(pCodePoint, procCallback); }

		virtual BOOL CreateTransCtx(LPCWSTR cwszContextName) // 번역 컨텍스트를 생성한다.
			{ return m_pATCApi_LL->CreateTransCtx(cwszContextName); }
		virtual BOOL DeleteTransCtx(LPCWSTR cwszContextName) // 번역 컨텍스트를 삭제한다.
			{ return m_pATCApi_LL->DeleteTransCtx(cwszContextName); }
		virtual BOOL TranslateUsingCtx(LPCWSTR cwszContextName, LPVOID pSrcData, int nSrcDataLen, LPVOID pTarBuf, int nTarBufLen) // 문자열을 번역한다.
			{ return m_pATCApi_LL->TranslateUsingCtx(cwszContextName, pSrcData, nSrcDataLen, pTarBuf, nTarBufLen); }

		virtual BOOL IsAppLocaleLoaded()	 // AppLocale 이 로드되었는지를 알아온다.
			{ return m_pATCApi_LL->IsAppLocaleLoaded(); }

		virtual BOOL SuspendAllThread()		// 후킹된 프로세스의 모든 쓰레드를 정지
			{ return m_pATCApi_LL->SuspendAllThread(); }
		virtual BOOL ResumeAllThread()		// 정지된 모든 쓰레드를 재개
			{ return m_pATCApi_LL->ResumeAllThread(); }
		virtual BOOL IsAllThreadSuspended()		// 모든 쓰레드가 정지했는지 확인
			{ return m_pATCApi_LL->IsAllThreadSuspended(); }

	public:
		IATCApi_LL *GetNakedATCApi_LL()	// 내부의 '진짜' ATCApi_LL 이 필요할 경우 사용한다. (단, 사용시 주의)
			{ return m_pATCApi_LL; }	

};

// 아랄트랜스 0.2 용 CATCApi_LL
// CATCApi_LL_0_2 : 아랄 트랜스 컨테이너 제공 API
//                  적용버전 0.2.20080518
// 주의: 아랄트랜스 0.2에서는 컨텍스트 / 우선도 개념이 없기 때문에 관련 설정은 무시되므로 개발시 주의할 것.
class CATCApi_LL_0_2 : public IATCApi_LL {
	protected:
		HMODULE m_hContainer;
		NS_ARALTRANS_0_2::CONTAINER_FUNCTION_ENTRY m_cEntry;
		BOOL m_bIsSuspended;

	public:
		CATCApi_LL_0_2()  : m_hContainer(NULL), m_bIsSuspended(FALSE) { Init();}

		NS_ARALTRANS_0_2::CONTAINER_FUNCTION_ENTRY *GetContainerFunctionEntryPointer() { return &m_cEntry; }

		virtual BOOL Init();
		virtual BOOL IsValid() { return (m_hContainer)?TRUE:FALSE; }

		///////////////////////////////////////////////////
		// 이 두 가지 API는 아랄트랜스 0.2 에서만 사용가능
		// 현재 로드된 알고리즘의 모듈 핸들을 가져온다.
		HMODULE GetCurAlgorithm() 
			{ return m_cEntry.pfnGetCurAlgorithm(); }
		// 현재 로드된 번역기의 모듈 핸들을 가져온다.
		HMODULE GetCurTranslator() 
			{ return m_cEntry.pfnGetCurTranslator(); }
		//
		///////////////////////////////////////////////////


		virtual BOOL HookWin32Api(LPCWSTR cszDllName, LPCWSTR cszFuncName, LPVOID pfnNew, int nPriority);
		virtual BOOL UnhookWin32Api(LPCWSTR cszDllName, LPCWSTR cszFuncName, LPVOID pfnNew);
		virtual LPVOID GetOrigWin32Api(LPCWSTR cszDllName, LPCWSTR cszFuncName);

		virtual BOOL HookCodePoint(LPVOID pCodePoint, PROC_HookCallback procCallback, int nPriority)
			{ return m_cEntry.pfnHookCodePoint(pCodePoint, (NS_ARALTRANS_0_2::PROC_HookCallback)procCallback); }
		virtual BOOL UnhookCodePoint(LPVOID pCodePoint, PROC_HookCallback procCallback)
			{ return m_cEntry.pfnUnhookCodePoint(pCodePoint); }

		virtual BOOL CreateTransCtx(LPCWSTR cwszContextName) { return TRUE; }
		virtual BOOL DeleteTransCtx(LPCWSTR cwszContextName) { return TRUE; }
		virtual BOOL TranslateUsingCtx(LPCWSTR cwszContextName, LPVOID pSrcData, int nSrcDataLen, LPVOID pTarBuf, int nTarBufLen)
			{ return m_cEntry.pfnTranslateText((LPCSTR)pSrcData, (LPSTR)pTarBuf, nTarBufLen); }

		virtual BOOL IsAppLocaleLoaded()
			{ return m_cEntry.pfnIsAppLocaleLoaded(); }

		// DefATContainer.h 0.2.20081012 이후에 추가된 함수
		virtual BOOL SuspendAllThread()
			{ return (m_cEntry.pfnSuspendAllThread)? m_cEntry.pfnSuspendAllThread():m_bIsSuspended=TRUE; }
		virtual BOOL ResumeAllThread()
			{ return (m_cEntry.pfnResumeAllThread)? m_cEntry.pfnResumeAllThread():m_bIsSuspended=FALSE,TRUE; }
		virtual BOOL IsAllThreadSuspended()
			{ return (m_cEntry.pfnIsAllThreadSuspended)? m_cEntry.pfnIsAllThreadSuspended():m_bIsSuspended; }
};

// 아랄트랜스 0.3 용 CATCApi_LL
// CATCApi_LL_0_3 : 아랄 트랜스 컨테이너 제공 API
//                  적용버전 0.3.20091218

class CATCApi_LL_0_3 : public IATCApi_LL {
	protected:
		HMODULE m_hContainer;
		NS_ARALTRANS_0_3::CONTAINER_PROC_ENTRY m_cEntry;

	public:
		CATCApi_LL_0_3() : m_hContainer(NULL) { Init(); }

		NS_ARALTRANS_0_3::CONTAINER_PROC_ENTRY *GetContainerProcEntryPointer() { return &m_cEntry; }

		virtual BOOL Init();
		virtual BOOL IsValid() { return (m_hContainer)?TRUE:FALSE; }

		virtual BOOL HookWin32Api(LPCWSTR cszDllName, LPCWSTR cszFuncName, LPVOID pfnNew, int nPriority)
			{ return m_cEntry.procHookWin32Api(cszDllName, cszFuncName, pfnNew, nPriority); }
		virtual BOOL UnhookWin32Api(LPCWSTR cszDllName, LPCWSTR cszFuncName, LPVOID pfnNew)
			{ return m_cEntry.procUnhookWin32Api(cszDllName, cszFuncName, pfnNew); }
		virtual LPVOID GetOrigWin32Api(LPCWSTR cszDllName, LPCWSTR cszFuncName);

		virtual BOOL HookCodePoint(LPVOID pCodePoint, PROC_HookCallback procCallback, int nPriority)
			{ return m_cEntry.procHookCodePoint(pCodePoint, (NS_ARALTRANS_0_3::PROC_HookCallback)procCallback, nPriority); }
		virtual BOOL UnhookCodePoint(LPVOID pCodePoint, PROC_HookCallback procCallback)
			{ return m_cEntry.procUnhookCodePoint(pCodePoint, (NS_ARALTRANS_0_3::PROC_HookCallback)procCallback); }

		virtual BOOL CreateTransCtx(LPCWSTR cwszContextName) 
			{ return m_cEntry.procCreateTransCtx(cwszContextName); }
		virtual BOOL DeleteTransCtx(LPCWSTR cwszContextName) 
			{ return m_cEntry.procDeleteTransCtx(cwszContextName); }
		virtual BOOL TranslateUsingCtx(LPCWSTR cwszContextName, LPVOID pSrcData, int nSrcDataLen, LPVOID pTarBuf, int nTarBufLen)
			{ return m_cEntry.procTranslateUsingCtx(cwszContextName, pSrcData, nSrcDataLen, pTarBuf, nTarBufLen); }

		virtual BOOL IsAppLocaleLoaded()
			{ return m_cEntry.procIsAppLocaleLoaded(); }

		virtual BOOL SuspendAllThread()
			{ return m_cEntry.procSuspendAllThread(); }
		virtual BOOL ResumeAllThread()
			{ return m_cEntry.procResumeAllThread(); }
		virtual BOOL IsAllThreadSuspended()
			{ return m_cEntry.procIsAllThreadSuspended(); }
};



// ATCApi 본체
extern CATCApi_LL g_cATCApi;


#endif //__ATCAPI_H__