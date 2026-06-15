#pragma once
class CGameObject
{
private:
	OBJECT_DRAW_TYPE						m_drawType;
	vector<class CComponent*>				m_components;

	std::variant<PLAYER_STATE, ENEMY_STATE, BG_STATE> m_curState; // GO의 State Enum을 Variant로 들고 있음
	int										m_stateSize; // GO의 Init 시작 부분에서 세팅됨

	bool									m_IsDead; // true라면 다음 프레임에서 레벨에서 빠질 객체 == 죽은
	
public:

	// CGameObject::Tick() 을 무조건 한 번은 실행시켜야 함.
	virtual void Tick();

	// CGameObject::Init() 을 무조건 한 번은 실행시켜야 함.
	virtual void Init();

	// Collision Mgr에서 충돌을 감지했을 때 실행되는 GO의 함수, 필수적으로 구현해야 함
	virtual void OnCollision(CGameObject* _colGO) = 0;

	void Destroy(); // 본인을 없앰.

public:
	bool IsDead() { return m_IsDead; }

	void SetDrawType(OBJECT_DRAW_TYPE _type) { m_drawType = _type; }
	OBJECT_DRAW_TYPE GetDrawType() { return m_drawType; }

	void AddComponent(COMPONENT_TYPE _type);
	CComponent* GetComponent(COMPONENT_TYPE _type) { return m_components[_type]; }
	const CComponent* GetComponent(COMPONENT_TYPE _type) const { return m_components[_type]; }

	void SetCurState(std::variant<PLAYER_STATE, ENEMY_STATE, BG_STATE> _curState) { m_curState = _curState; }
	std::variant<PLAYER_STATE, ENEMY_STATE, BG_STATE> GetCurState() { return m_curState; }

	void SetStateSize(int _stateSize) { m_stateSize = _stateSize; }
	int GetStateSize() { return m_stateSize; }

public:
	CGameObject() = delete;
	CGameObject(OBJECT_DRAW_TYPE _type);
	virtual ~CGameObject();
};

