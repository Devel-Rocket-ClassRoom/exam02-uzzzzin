#include "pch.h"
#include "CLevelMgr.h"
#include "CLevel.h"

#include "CTransform.h"


#include "Cplayer.h"
#include "CBackGround.h"
#include "CEnemy.h"
#include "CMovement.h"

void CLevelMgr::Init()
{
	CLevel* pCurLevel = new CLevel;
	m_curLevel = pCurLevel;

	// ÄÁÅÙÃ÷ ±¸Çö
	// =================================================
	
	// BackGround
	CBackGround* pBG = new CBackGround;
	pBG->AddComponent(COMPONENT_TYPE::TRANSFORM);
	pBG->AddComponent(COMPONENT_TYPE::RENDER);

	static_cast<CTransform*>(pBG->GetComponent(TRANSFORM))->SetPos(Vec2(0, 0));
	m_curLevel->AddObject(pBG, pBG->GetDrawType());

	// Player
	CPlayer* pPlayer = new CPlayer;
	pPlayer->AddComponent(COMPONENT_TYPE::TRANSFORM);
	pPlayer->AddComponent(COMPONENT_TYPE::MOVEMENT);
	pPlayer->AddComponent(COMPONENT_TYPE::RENDER);
	CUR_LEVEL->SetPlayer(pPlayer);
	static_cast<CTransform*>(pPlayer->GetComponent(TRANSFORM))->SetPos(Vec2(70,20));
	m_curLevel->AddObject(pPlayer, pPlayer->GetDrawType());

	// Enemy
	CEnemy* pTestEnemy = new CEnemy(1);
	pTestEnemy->AddComponent(COMPONENT_TYPE::TRANSFORM);
	pTestEnemy->AddComponent(COMPONENT_TYPE::MOVEMENT);
	pTestEnemy->AddComponent(COMPONENT_TYPE::RENDER);

	//static_cast<CTransform*>(pTestEnemy->GetComponent(TRANSFORM))->SetPos(Vec2(30, 15));
	//static_cast<CMovement*>(pTestEnemy->GetComponent(MOVEMENT))->SetMaxSpeed(15.f);

	m_curLevel->AddObject(pTestEnemy, pTestEnemy->GetDrawType());

	//pTestEnemy = new CEnemy;
	//pTestEnemy->AddComponent(COMPONENT_TYPE::TRANSFORM);
	//pTestEnemy->AddComponent(COMPONENT_TYPE::MOVEMENT);
	//pTestEnemy->AddComponent(COMPONENT_TYPE::RENDER);

	////static_cast<CTransform*>(pTestEnemy->GetComponent(TRANSFORM))->SetPos(Vec2(30, 15));
	//static_cast<CMovement*>(pTestEnemy->GetComponent(MOVEMENT))->SetMaxSpeed(15.f);

	//m_curLevel->AddObject(pTestEnemy, pTestEnemy->GetDrawType());

	//pTestEnemy = new CEnemy;
	//pTestEnemy->AddComponent(COMPONENT_TYPE::TRANSFORM);
	//pTestEnemy->AddComponent(COMPONENT_TYPE::MOVEMENT);
	//pTestEnemy->AddComponent(COMPONENT_TYPE::RENDER);

	////static_cast<CTransform*>(pTestEnemy->GetComponent(TRANSFORM))->SetPos(Vec2(30, 15));
	//static_cast<CMovement*>(pTestEnemy->GetComponent(MOVEMENT))->SetMaxSpeed(15.f);

	//m_curLevel->AddObject(pTestEnemy, pTestEnemy->GetDrawType());
	// =================================================

	m_curLevel->Init();
}