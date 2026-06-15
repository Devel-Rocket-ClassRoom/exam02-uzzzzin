#pragma once

#define DT CTimeMgr::GetInst()->GetDeltaTime()
#define CUR_LEVEL CLevelMgr::GetInst()->GetCurLevel()

// Key
#define KEY_CHECK(Key, State) CKeyMgr::GetInst()->GetKeyState(Key) == State
#define KEY_TAP(Key)		KEY_CHECK(Key, TAP)
#define KEY_PRESSED(Key)	KEY_CHECK(Key, PRESSED)
#define KEY_RELEASED(Key)	KEY_CHECK(Key, RELEASED)
#define KEY_NONE(Key)		KEY_CHECK(Key, NONE)

// AddRenderData
#define ADDRENDERDATA(state, data) static_cast<CRenderComponent*>(GetComponent(RENDER))->AddRenderData(state, data);

// GO To Component
#define GET_RENDER static_cast<CRenderComponent*>(GetComponent(RENDER))
#define GET_MOVEMENT static_cast<CMovement*>(GetComponent(MOVEMENT))
#define GET_TRANSFORM static_cast<CTransform*>(GetComponent(TRANSFORM))

// To Other Component
#define GET_OWNER_RENDER static_cast<CRenderComponent*>(GetOwner()->GetComponent(RENDER))
#define GET_OWNER_MOVEMENT static_cast<CMovement*>(GetOwner()->GetComponent(MOVEMENT))
#define GET_OWNER_TRANSFORM static_cast<CTransform*>(GetOwner()->GetComponent(TRANSFORM))

