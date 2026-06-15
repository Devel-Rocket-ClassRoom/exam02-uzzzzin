#include "pch.h"
#include "CProjectMgr.h"

#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CLevelMgr.h"
#include "CGameSystemMgr.h"
#include "CCollisionMgr.h"
#include "CRenderMgr.h"

CProjectMgr::CProjectMgr()
	: bIsRunGame(true)
{
}

CProjectMgr::~CProjectMgr()
{
}

void CProjectMgr::Init()
{
	CTimeMgr::GetInst()->Init();
	CKeyMgr::GetInst()->Init();
	CLevelMgr::GetInst()->Init();
	CCollisionMgr::GetInst()->Init();
	CGameSystemMgr::GetInst()->Init();
	CRenderMgr::GetInst()->Init();
}

void CProjectMgr::Tick()
{
	CTimeMgr::GetInst()->Tick();
	CKeyMgr::GetInst()->Tick();
	CLevelMgr::GetInst()->Tick();
	CGameSystemMgr::GetInst()->Tick();
	CCollisionMgr::GetInst()->Tick();
	CRenderMgr::GetInst()->Tick();
}