#include "pch.h"
#include "CGameSystemMgr.h"
#include "CTimeMgr.h"
#include "CLevelMgr.h"
#include "CRenderMgr.h"
#include "CLevel.h"
#include "CPlayer.h"
#include "CEnemy.h"
#include "CProjectMgr.h"

CGameSystemMgr::CGameSystemMgr()
	: m_fishMoveRange_TopLeft(Vec2(3,11))
	, m_fishMoveRange_DownRight(Vec2(177,32))
	, m_accTime(0.f)
	, m_duration(3.f)
	, m_gameState(GAME_STATE::IN_GAME)
{
	m_fishMoveRange = m_fishMoveRange_DownRight - m_fishMoveRange_TopLeft;
	
	haveEatEnemy_GoLevelUP.resize(3);
	
	// Level 1
	haveEatEnemy_GoLevelUP[0][0] = 3;
	haveEatEnemy_GoLevelUP[0][1] = 0;
	haveEatEnemy_GoLevelUP[0][2] = 0;
	haveEatEnemy_GoLevelUP[0][3] = 0;

	// Level 2
	haveEatEnemy_GoLevelUP[1][0] = 3;
	haveEatEnemy_GoLevelUP[1][1] = 3;
	haveEatEnemy_GoLevelUP[1][2] = 0;
	haveEatEnemy_GoLevelUP[1][3] = 0;

	// Level 3
	haveEatEnemy_GoLevelUP[2][0] = 2;
	haveEatEnemy_GoLevelUP[2][1] = 2;
	haveEatEnemy_GoLevelUP[2][2] = 2;
	haveEatEnemy_GoLevelUP[2][3] = 0;

}

CGameSystemMgr::~CGameSystemMgr()
{
	int a = 0;
}

void CGameSystemMgr::Init()
{
}

void CGameSystemMgr::Tick()
{

	UI();

	// Event 처리
	HandleEvent();

	// Level 로직 처리
	int iCurPlayerLevel = static_cast<CPlayer*>(CUR_LEVEL->GetPlayer())->GetLevel();
	switch (iCurPlayerLevel)
	{
	case 1 :
		stage1(); break;
	case 2 :
		stage2(); break;
	case 3 :
		stage3(); break;
	default:
			int a = 0;
		break;
	}
}

void CGameSystemMgr::HandleEvent()
{
	while (true)
	{
		if (true == m_Events.empty())
			break;

		switch (m_Events.front().eventType)
		{
		case EVENT_TYPE::PLAYER_DIE: PlayerDie(); m_Events.pop(); break;
			break;
		case EVENT_TYPE::PLAYER_LEVEL_UP: PlayerLevelUp();  m_Events.pop(); break;
		case EVENT_TYPE::PLAYER_ATTACK_ENEMY: PlayerAttackEnemy(m_Events.front()); m_Events.pop(); break;
		case EVENT_TYPE::PLAYER_WIN: PlayerWin(); m_Events.pop(); break;
		}
	}
}

void CGameSystemMgr::stage1()
{
	// 3초마다 레벨1의 Enemy 스폰시키기
	if(m_accTime > m_duration)
	{
		//spawnEnemy
		int iRandomLevel = rand() % 2 + 1;
		CEnemy* pSpawnEnemy = new CEnemy(iRandomLevel);
		pSpawnEnemy->AddComponent(COMPONENT_TYPE::TRANSFORM);
		pSpawnEnemy->AddComponent(COMPONENT_TYPE::MOVEMENT);
		pSpawnEnemy->AddComponent(COMPONENT_TYPE::RENDER);

		CUR_LEVEL->AddObject(pSpawnEnemy, pSpawnEnemy->GetDrawType());
		pSpawnEnemy->Init();

		m_accTime = 0;
	}
	else
		m_accTime += DT;

	for (int i = 0; i < 4; ++i)
	{
		// 스테이지에서 죽일 Enemy의 개수가 남아있다면
		if (0 < haveEatEnemy_GoLevelUP[0][i])
			return;
	}

	// 죽일 Enemy의 개수가 남아있지 않다면 레벨 업!
	tEventType tEvent;
	tEvent.eventType = EVENT_TYPE::PLAYER_LEVEL_UP;
	AddEvent(tEvent);
}

void CGameSystemMgr::stage2()
{
	// 3초마다 레벨1~3의 Enemy 스폰시키기
	if (m_accTime > m_duration)
	{
		//spawnEnemy
		int iRandomLevel = rand() % 3 + 1;
		CEnemy* pSpawnEnemy = new CEnemy(iRandomLevel);
		pSpawnEnemy->AddComponent(COMPONENT_TYPE::TRANSFORM);
		pSpawnEnemy->AddComponent(COMPONENT_TYPE::MOVEMENT);
		pSpawnEnemy->AddComponent(COMPONENT_TYPE::RENDER);

		CUR_LEVEL->AddObject(pSpawnEnemy, pSpawnEnemy->GetDrawType());
		pSpawnEnemy->Init();

		m_accTime = 0;
	}
	else
		m_accTime += DT;

	for (int i = 0; i < 4; ++i)
	{
		// 스테이지에서 죽일 Enemy의 개수가 남아있다면
		if (0 < haveEatEnemy_GoLevelUP[1][i])
			return;
	}

	// 죽일 Enemy의 개수가 남아있지 않다면 레벨 업!
	tEventType tEvent;
	tEvent.eventType = EVENT_TYPE::PLAYER_LEVEL_UP;
	AddEvent(tEvent);
}

void CGameSystemMgr::stage3()
{
	// 3초마다 레벨1~4의 Enemy 스폰시키기
	if (m_accTime > m_duration)
	{
		//spawnEnemy
		int iRandomLevel = rand() % 4 + 1;
		CEnemy* pSpawnEnemy = new CEnemy(iRandomLevel);
		pSpawnEnemy->AddComponent(COMPONENT_TYPE::TRANSFORM);
		pSpawnEnemy->AddComponent(COMPONENT_TYPE::MOVEMENT);
		pSpawnEnemy->AddComponent(COMPONENT_TYPE::RENDER);

		CUR_LEVEL->AddObject(pSpawnEnemy, pSpawnEnemy->GetDrawType());
		pSpawnEnemy->Init();

		m_accTime = 0;
	}
	else
		m_accTime += DT;

	for (int i = 0; i < 4; ++i)
	{
		// 스테이지에서 죽일 Enemy의 개수가 남아있다면
		if (0 < haveEatEnemy_GoLevelUP[2][i])
			return;
	}

	// 죽일 Enemy의 개수가 남아있지 않다면 레벨 업!
	tEventType tEvent;
	tEvent.eventType = EVENT_TYPE::PLAYER_WIN;
	AddEvent(tEvent);
}

void CGameSystemMgr::UI()
{
	wstring pLevel = std::to_wstring((CUR_LEVEL->GetPlayer()->GetLevel()));
	CRenderMgr::GetInst()->DrawTextToBuffer(1, 0, L"Player Level : ", FG_BRIGHT_WHITE);
	CRenderMgr::GetInst()->DrawTextToBuffer(16, 0, pLevel, FG_BRIGHT_WHITE);

	wstring pHP = std::to_wstring((CUR_LEVEL->GetPlayer()->GetHP()));
	CRenderMgr::GetInst()->DrawTextToBuffer(1, 1, L"Player HP : ", FG_BRIGHT_WHITE);
	CRenderMgr::GetInst()->DrawTextToBuffer(13, 1, pHP, FG_BRIGHT_WHITE);

	CRenderMgr::GetInst()->DrawTextToBuffer(1, 2, L"레벨업까지 처치해야 하는 몬스터", FG_ORANGE);
	for (int i = 0; i < 4; ++i)
	{
		CRenderMgr::GetInst()->DrawTextToBuffer(1, 3 + i, L"Level ", FG_BRIGHT_WHITE);
		CRenderMgr::GetInst()->DrawTextToBuffer(7, 3 + i, std::to_wstring(i) + L" : ", FG_BRIGHT_WHITE);
		int leftE = haveEatEnemy_GoLevelUP[CUR_LEVEL->GetPlayer()->GetLevel()-1][i];
		if (leftE <= 0)
			leftE = 0;
		CRenderMgr::GetInst()->DrawTextToBuffer(11, 3 + i, std::to_wstring(leftE), FG_ORANGE);
	}
}

void CGameSystemMgr::PlayerAttackEnemy(const tEventType& _event)
{
	CPlayer* pPlayer = (CPlayer*)_event.param0; // = Player
	int iPLevel = pPlayer->GetLevel() - 1;
	int iELevel = _event.param1 - 1; // = 죽인 몬스터의 레벨

	haveEatEnemy_GoLevelUP[iPLevel][iELevel] -= 1;
}

void CGameSystemMgr::PlayerLevelUp()
{
	CPlayer* curPlayer = static_cast<CPlayer*>(CUR_LEVEL->GetPlayer());
	CPlayer* newPlayer = new CPlayer(*curPlayer);
	
	curPlayer->Destroy();
	vector<CGameObject*> cur = CUR_LEVEL->GetObjectVec(newPlayer->GetDrawType());
	CUR_LEVEL->AddObject(newPlayer, newPlayer->GetDrawType());
	newPlayer->Init();
	CUR_LEVEL->SetPlayer(newPlayer);
	
	CLevel* pLevel = CUR_LEVEL;
	newPlayer;
}

void CGameSystemMgr::PlayerDie()
{
	int a = 0;
	//std::cout << "플레이어가 죽어서 게임이 종료되었습니다...";
	//CProjectMgr::GetInst()->SetIsRunGame(false);
	m_gameState = GAME_STATE::GAME_OVER;
}

void CGameSystemMgr::PlayerWin()
{
	int a = 0;
	//std::cout << "플레이어가 퀘스트를 달성해 게임을 승리하였습니다...";
	//CProjectMgr::GetInst()->SetIsRunGame(false);
	m_gameState = GAME_STATE::GAME_WIN;
}
