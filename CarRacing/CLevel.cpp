#include "pch.h"
#include "CLevel.h"
#include "CGameObject.h"
#include "CLevelMgr.h"

CLevel::CLevel()
	: m_objects()
{
	for (int i = 0; i < OBJECT_DRAW_TYPE_END; ++i)
	{
		m_objects.push_back(vector<CGameObject*>());
	}
}

CLevel::~CLevel()
{
	for (int i = 0; i < m_objects.size(); ++i)
	{
		for (int j = 0; j < m_objects[i].size(); ++j)
		{
			delete m_objects[i][j];
			m_objects[i][j] = nullptr;
		}
	}

	for (int i = 0; i < m_dieGOs.size(); ++i)
	{
		delete m_dieGOs[i];
		m_dieGOs[i] = nullptr;
	}
}

void CLevel::AddObject(CGameObject* _object, OBJECT_DRAW_TYPE _type)
{
	switch (_type)
	{
	case OBJECT_DRAW_TYPE::BACKGROUND:
		m_objects[(UINT)OBJECT_DRAW_TYPE::BACKGROUND].push_back(_object); break;
	case OBJECT_DRAW_TYPE::PLAYER:
		m_objects[(UINT)OBJECT_DRAW_TYPE::PLAYER].push_back(_object); break;
	case OBJECT_DRAW_TYPE::ENEMY:
		m_objects[(UINT)OBJECT_DRAW_TYPE::ENEMY].push_back(_object); break;
	case OBJECT_DRAW_TYPE::DECORATION:
		m_objects[(UINT)OBJECT_DRAW_TYPE::DECORATION].push_back(_object); break;
	case OBJECT_DRAW_TYPE::UI:
		m_objects[(UINT)OBJECT_DRAW_TYPE::UI].push_back(_object); break;
	}
}

void CLevel::Init()
{
	for (int type = 0; type < OBJECT_DRAW_TYPE_END; ++type)
	{
		int iVecSize = m_objects[type].size();

		for (int j = 0; j < iVecSize; ++j)
		{
			m_objects[type][j]->Init();
		}
	}
}

void CLevel::Tick()
{
	// Tick
	for (int type = 0; type < OBJECT_DRAW_TYPE_END; ++type)
	{
		int iVecSize = m_objects[type].size();

		for (int j = 0; j < iVecSize; ++j)
		{
			m_objects[type][j]->Tick();
		}
	}

	// Level GO들의 모든 동작이 끝나고, Level을 마무리하는 시점에서
	// 레벨을 비우고 죽음 처리된 GO 빼고 모두 다시 레벨에 담음 
	vector<vector<CGameObject*>> m_temp = std::move(m_objects);
	m_objects.clear();

	for (int type = 0; type < OBJECT_DRAW_TYPE_END; ++type)
	{
		m_objects.push_back(vector<CGameObject*>());
		int iVecSize = m_temp[type].size();

		for (int j = 0; j < iVecSize; ++j)
		{
			if (false == m_temp[type][j]->IsDead())
			{
				CUR_LEVEL->AddObject(m_temp[type][j], (OBJECT_DRAW_TYPE)type);
			}
			else
			{
				// 죽은 건 따로 빼뒀다가 메모리 해제
				m_dieGOs.push_back(m_temp[type][j]);
			}
		}
	}

	m_temp.clear();
}