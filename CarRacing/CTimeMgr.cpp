#include "pch.h"
#include "CTimeMgr.h"

CTimeMgr::CTimeMgr()
	: m_Frequency{}
	, m_PrevCount{}
	, m_CurCount{}
	, m_DeltaTime()
{
}

CTimeMgr::~CTimeMgr()
{
}

void CTimeMgr::Init()
{
	// 1초에 몇 프레임이 진행되는 지 알 수 있음
	QueryPerformanceFrequency(&m_Frequency);

	// 타이머 시작 이후 틱이 몇 번 돌았는지 알 수 있음
	QueryPerformanceCounter(&m_PrevCount);
}

void CTimeMgr::Tick()
{
	QueryPerformanceCounter(&m_CurCount);

	// Delta Time = ( 현재 틱 돈 횟수 - 과거 틱 돈 횟수 ) / 1초에 진행되는 프레임 수
	// = 이전 프레임과 현재 프레임의 시간 차를 1초 단위로 변환한 값
	m_DeltaTime = float(m_CurCount.QuadPart - m_PrevCount.QuadPart) / float(m_Frequency.QuadPart);
	//std::cout << "DT : " << m_DeltaTime << std::endl;
	m_PrevCount = m_CurCount;

}
