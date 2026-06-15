#pragma once
class CGameObject;

class CLevel
{
private:
	vector<vector<CGameObject*>> m_objects; // 레벨에 들어있는 오브젝트들, OBJECT_TYPE마다 관리

	vector<CGameObject*> m_dieGOs; // 죽은 오브젝트가 모여있는 곳. 

	class CPlayer* m_Player;

public:
	vector<CGameObject*>& GetObjectVec(OBJECT_DRAW_TYPE _type) { return m_objects[(UINT)_type]; }
	void SetPlayer(class CPlayer* _player) { m_Player = _player; }
	class CPlayer* GetPlayer() { return m_Player; }
	void AddObject(CGameObject* _object, OBJECT_DRAW_TYPE _type);

public:
	void Init();
	void Tick();

public:
	CLevel();
	~CLevel();
};

