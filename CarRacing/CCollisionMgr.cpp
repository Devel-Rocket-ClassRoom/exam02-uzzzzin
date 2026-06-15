#include "pch.h"
#include "CCollisionMgr.h"
#include "CLevelMgr.h"
#include "CLevel.h"
#include "CRenderComponent.h"
#include "CPlayer.h"
#include "CEnemy.h"
#include "CTransform.h"

CCollisionMgr::CCollisionMgr()
{
}

CCollisionMgr::~CCollisionMgr()
{
}

void CCollisionMgr::Init()
{

}

void CCollisionMgr::Tick()
{
	CPlayer* pPlayer = static_cast<CPlayer*>(CUR_LEVEL->GetPlayer());
	vector<CGameObject*> pEnemies = CUR_LEVEL->GetObjectVec(ENEMY);

	if (nullptr == pPlayer || true == pEnemies.empty())
		return;

	for (int i = 0; i < pEnemies.size(); ++i)
	{
		if (true == CheckCollision(pPlayer, static_cast<CEnemy*>(pEnemies[i]))) // 충돌!
		{
			// 각각 충돌 관련 로직 진행
			pPlayer->OnCollision(pEnemies[i]);
			pEnemies[i]->OnCollision(pPlayer);
		}
	}
}

bool CCollisionMgr::CheckCollision(CPlayer* _player, CEnemy* _enemy)
{
	PLAYER_STATE playerCurState = std::visit([](auto&& state) { return static_cast<PLAYER_STATE>(state); }, _player->GetCurState());
	ENEMY_STATE enemyCurState = std::visit([](auto&& state) { return static_cast<ENEMY_STATE>(state);}, _enemy->GetCurState());

	// GO들의 현재 State에 해당하는 RenderData를 가져옴
	const vector<tCellRenderData> playerData = static_cast<CRenderComponent*>(_player->GetComponent(RENDER))->GetRenderData(playerCurState);
	const vector<tCellRenderData> enemyData = static_cast<CRenderComponent*>(_enemy->GetComponent(RENDER))->GetRenderData(enemyCurState);

	Vec2 vPlayerPos, vEnemyPos;

	// 서로 현재 월드 위치에 RenderData에 든 오프셋 값을 더해 RenderData의 진짜 좌표를 구함
	// Player, Enemy 서로 그 좌표에 있었는지 확인 --> 충돌 감지
	for (int i = 0; i < playerData.size(); ++i)
	{
		vPlayerPos = static_cast<CTransform*>(_player->GetComponent(TRANSFORM))->GetPos();
		vPlayerPos += playerData[i].position;

		for (int j = 0; j < enemyData.size(); ++j)
		{
			vEnemyPos = static_cast<CTransform*>(_enemy->GetComponent(TRANSFORM))->GetPos() + enemyData[j].position;

			if ((int)vPlayerPos.x == (int)vEnemyPos.x && (int)vPlayerPos.y == (int)vEnemyPos.y)
				return true;
		}
	}
	return false;
}

