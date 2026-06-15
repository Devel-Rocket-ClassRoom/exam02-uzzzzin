#include "pch.h"
#include "CEnemy.h"
#include "CGameSystemMgr.h"
#include "CRenderComponent.h"
#include "CTransform.h"
#include "CMovement.h"

CEnemy::CEnemy(UINT _Level)
	: CGameObject(OBJECT_DRAW_TYPE::ENEMY)
	, m_level(_Level)
	, bFirstGoInRange(true)
{
	// 기본 데이터 저장
	m_MaxSpeed[0] = 8;
	m_MaxSpeed[1] = 25;
	m_MaxSpeed[2] = 20;
	m_MaxSpeed[3] = 20;
}

CEnemy::~CEnemy()
{
}

void CEnemy::Init()
{
	SetStateSize(ENEMY_STATE_END);

	CGameObject::Init();

	// RENDERDATA Setting
	tCellRenderData desc;
	if (1 == m_level)
	{
		// ENEMY_MOVE : LEFT <>< ~
		desc = { Vec2(-3, -1), FG_GREEN, L'o' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(-2, 0), FG_GREEN, L'°' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(0, 0), FG_GREEN, L'<' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(1, 0), FG_GREEN, L'>' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(2, 0), FG_GREEN, L'<' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(4, 0), FG_WHITE, L'~' };
		ADDRENDERDATA(ENEMY_MOVE, desc);

		// ENEMY_MOVE : RIGHT ~ ><>
		desc = { Vec2(-2, 0), FG_WHITE, L'~' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(0, 0), FG_GREEN, L'>' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(1, 0), FG_GREEN, L'<' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(2, 0), FG_GREEN, L'>' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		
		desc = { Vec2(4, 0), FG_GREEN, L'°' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(5, -1), FG_GREEN, L'o' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
	}

	else if (2 == m_level)
	{
		// ENEMY_MOVE : LEFT o° <#)>< ~
		desc = { Vec2(-3, -1), FG_YELLOW, L'o' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(-2, 0), FG_YELLOW, L'°' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(0, 0), FG_WHITE, L'<' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(1, 0), FG_BLUE, L'#' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(2, 0), FG_WHITE, L')' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(3, 0), FG_YELLOW, L'>' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(4, 0), FG_YELLOW, L'<' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(7, 0), FG_YELLOW, L'~' };
		ADDRENDERDATA(ENEMY_MOVE, desc);

		// ENEMY_MOVE : RIGHT ~ ><(#> °o
		desc = { Vec2(-3, -0), FG_YELLOW, L'~' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(0, 0), FG_WHITE, L'>' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(1, 0), FG_WHITE, L'<' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(2, 0), FG_WHITE, L'(' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(3, 0), FG_BLUE, L'#' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(4, 0), FG_WHITE, L'>' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(6, 0), FG_YELLOW, L'°' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(7, -1), FG_YELLOW, L'o' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
	}

	else if(3 == m_level)
	{
		// ENEMY_MOVE : LEFT °o <#)))>< ≈≈
		desc = { Vec2(-3, -1), FG_LIGHT_GREEN, L'o' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(-2, 0), FG_LIGHT_GREEN, L'°' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(0, 0), FG_RED, L'<' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(1, 0), FG_RED, L'#' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(2, 0), FG_LIGHT_GREEN, L')' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(3, 0), FG_LIGHT_GREEN, L')' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(4, 0), FG_LIGHT_GREEN, L')' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(5, 0), FG_RED, L'>' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(6, 0), FG_RED, L'<' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(9, 0), FG_LIGHT_GREEN, L'~' };
		ADDRENDERDATA(ENEMY_MOVE, desc);

		// ENEMY_MOVE : RIGHT ~ ><(((#> °o
		desc = { Vec2(0, 0), FG_LIGHT_GREEN, L'~' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(3, 0), FG_RED, L'>' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(4, 0), FG_RED, L'<' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(5, 0), FG_LIGHT_GREEN, L'(' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(6, 0), FG_LIGHT_GREEN, L'(' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(7, 0), FG_LIGHT_GREEN, L'(' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(8, 0), FG_RED, L'#' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(9, 0), FG_RED, L'>' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(11, 0), FG_LIGHT_GREEN, L'°' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(12, -1), FG_LIGHT_GREEN, L'o' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
	}

	else if(4 == m_level)
	{ 
		// ENEMY_MOVE : LEFT
		// _____/(_____/ 13
		// >'__ ____v--\ 12
		//     \(        2  
		desc = { Vec2(-5, -2), FG_LIGHT_PINK, L'o' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(-4, -1), FG_LIGHT_PINK, L'o' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(-3, 0), FG_LIGHT_PINK, L'°' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(0, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(1, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(2, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(3, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(4, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(5, -1), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(6, -1), FG_BRIGHT_WHITE, L'(' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(7, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(8, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(9, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(10, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(11, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(12, -1), FG_LIGHT_PINK, L'/' };
		ADDRENDERDATA(ENEMY_MOVE, desc);

		desc = { Vec2(0, 0), FG_LIGHT_PINK, L'>' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(1, 0), FG_BRIGHT_WHITE, L'\'' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(2, 0), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(3, 0), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(5, 0), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(6, 0), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(7, 0), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(8, 0), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(9, 0), FG_BRIGHT_WHITE, L'v' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(10, 0), FG_LIGHT_PINK, L'-' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(11, 0), FG_LIGHT_PINK, L'-' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(12, 0), FG_LIGHT_PINK, L'\\' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(16, 0), FG_LIGHT_PINK, L'-' };
		ADDRENDERDATA(ENEMY_MOVE, desc);

		desc = { Vec2(4, 1), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(ENEMY_MOVE, desc);
		desc = { Vec2(5, 1), FG_BRIGHT_WHITE, L'(' };
		ADDRENDERDATA(ENEMY_MOVE, desc);

		// ENEMY_MOVE : RIGHT
		// \_____)\_____
		// /--v____ __`<
		//         )/
		desc = { Vec2(-4, 0), FG_LIGHT_PINK, L'-' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(0, -1), FG_LIGHT_PINK, L'\\' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(1, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(2, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(3, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(4, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(5, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(6, -1), FG_BRIGHT_WHITE, L')' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(7, -1), FG_BRIGHT_WHITE, L'\\' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(8, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(9, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(10, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(11, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(12, -1), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		
		desc = { Vec2(0, 0), FG_LIGHT_PINK, L'/' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(1, 0), FG_LIGHT_PINK, L'-' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(2, 0), FG_LIGHT_PINK, L'-' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(3, 0), FG_BRIGHT_WHITE, L'v' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(4, 0), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(5, 0), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(6, 0), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(7, 0), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(9, 0), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(10, 0), FG_LIGHT_PINK, L'_' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(11, 0), FG_BRIGHT_WHITE, L'\'' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(12, 0), FG_LIGHT_PINK, L'<' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);

		desc = { Vec2(8, 1), FG_BRIGHT_WHITE, L')' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(9, 1), FG_BRIGHT_WHITE, L'/' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);


		desc = { Vec2(17, -2), FG_LIGHT_PINK, L'o' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(16, -1), FG_LIGHT_PINK, L'o' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
		desc = { Vec2(15, 0), FG_LIGHT_PINK, L'°' };
		ADDRENDERDATA(ENEMY_MOVE + ENEMY_STATE_END, desc);
	}


	int speed = m_MaxSpeed[m_level-1];
	// Enemy 초기 세팅
	GET_MOVEMENT->SetMaxSpeed(speed);
	SetCurState(ENEMY_MOVE); // Enemy는 계속 움직이는중...
	GET_TRANSFORM->SetPos(SetRandomSpawnPos()); // 랜덤 위치 스폰 

}

void CEnemy::OnCollision(CGameObject* _colGO)
{
	//Destroy();
}

Vec2 CEnemy::SetRandomSpawnPos()
{
	// Y : 바운딩 범위 안으로 랜덤 좌표 생성
	// X : 바운딩 범위 밖 (== 화면 밖) 랜덤 좌표 생성 (갑자기 뿅 생기는 게 아니라.. 서서히 흘러온 걸 의도함)
	Vec2 vSpawnPos = {};
	Vec2 vTopLeftRange = CGameSystemMgr::GetInst()->GetFishMoveRangeTopLeft();
	Vec2 vDownRightRange = CGameSystemMgr::GetInst()->GetFishMoveRangeDownRight();

	vSpawnPos.y = rand() % 19 + 11;
	bool bX = rand() % 2;
	if (bX)
	{
		// 왼쪽 스폰
		vSpawnPos.x = -15;
		GET_RENDER->SetRenderDir(MOVE_RIGHT);
	}
	else
	{
		// 오른쪽 스폰
		vSpawnPos.x = 180;
		GET_RENDER->SetRenderDir(MOVE_LEFT);
	}

	return vSpawnPos;
}

void CEnemy::Tick()
{
	CGameObject::Tick();

	 ENEMY_STATE curState = std::visit([](auto&& state) { return static_cast<ENEMY_STATE>(state);}, GetCurState());
	 if (ENEMY_STATE::ENEMY_MOVE == curState)
	 {
		 GET_TRANSFORM->SetDir(GET_RENDER->GetRenderDir());
	 }

	 // 범위를 벗어나려 하면.. 강제로 밀어 넣어줌
	 Vec2 vCurPos = GET_TRANSFORM->GetPos();

	 Vec2 vTopLeftRange = CGameSystemMgr::GetInst()->GetFishMoveRangeTopLeft();
	 Vec2 vDownRightRange = CGameSystemMgr::GetInst()->GetFishMoveRangeDownRight();

	 // 처음에 화면으로 진입중 && 화면 안으로 들어오면 스위치는 꺼줌
	 if((true == bFirstGoInRange) && (vTopLeftRange.x < vCurPos.x && vDownRightRange.x > vCurPos.x))
		 bFirstGoInRange = false;
 
	 if (vCurPos.x >= vDownRightRange.x + 15 && false == bFirstGoInRange)
	 {
		 // 제일 오른쪽에 닿음 -> 움직임 방향 변경
		 GET_RENDER->SetRenderDir(MOVE_LEFT);
		 GET_TRANSFORM->SetDir(MOVE_LEFT);
	 }

	 if (vCurPos.x <= vTopLeftRange.x - 25 && false == bFirstGoInRange)
	 {
		 // 제일 왼쪽에 닿음 -> 움직임 방향 변경
		 GET_TRANSFORM->SetDir(MOVE_RIGHT);
		 GET_RENDER->SetRenderDir(MOVE_RIGHT);
	 }

	 if (vCurPos.y >= vDownRightRange.y)
		 vCurPos.y = vDownRightRange.y;

	 if (vCurPos.y <= vTopLeftRange.y)
		 vCurPos.y = vTopLeftRange.y;

	 GET_TRANSFORM->SetPos(vCurPos);
}