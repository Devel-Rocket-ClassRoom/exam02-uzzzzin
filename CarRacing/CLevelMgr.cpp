#include "pch.h"
#include "CLevelMgr.h"
#include "CLevel.h"

CLevelMgr::CLevelMgr()
	: m_curLevel(nullptr)
{
}

CLevelMgr::~CLevelMgr()
{
	if(nullptr != m_curLevel)
		delete m_curLevel;
}

void CLevelMgr::Tick()
{
	m_curLevel->Tick();
}


void CLevelMgr::ChangeLevel(CLevel* _nextLevel)
{
	if (nullptr != m_curLevel)
	{
		delete m_curLevel;
		m_curLevel = nullptr;
	}

	m_curLevel = _nextLevel;
}