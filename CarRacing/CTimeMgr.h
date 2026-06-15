#pragma once
#include "CSingleton.h"
class CTimeMgr :
    public CSingleton<CTimeMgr>
{
private:
    LARGE_INTEGER	m_Frequency;	// 초당 프레임 카운트 수

    LARGE_INTEGER	m_PrevCount;	// 이전 프레임 카운트 수
    LARGE_INTEGER	m_CurCount;		// 현재 프레임 카운트 수

    float           m_DeltaTime;    // 한 프레임 도는 데에 걸린 시간

public:
    float GetDeltaTime() { return m_DeltaTime; }

public:
    void Init();
    void Tick();

private:
    CTimeMgr();
    CTimeMgr(const CTimeMgr& _origin) = delete;
    ~CTimeMgr();

    friend class CSingleton<CTimeMgr>;
};

