#include "pch.h"
#include "CGameObject.h"
#include "CTransform.h"
#include "CMovement.h"
#include "CRenderComponent.h"

CGameObject::CGameObject(OBJECT_DRAW_TYPE _type)
	: m_drawType(_type)
	, m_components()
	, m_IsDead(false)
{
	for (int i = 0; i < COMPONENT_TYPE::COMPONENT_TYPE_END; ++i)
	{
		m_components.push_back(nullptr);
	}
}

CGameObject::~CGameObject()
{
	for (int i = 0; i < COMPONENT_TYPE::COMPONENT_TYPE_END; ++i)
	{
		delete m_components[i];
		m_components[i] = nullptr;
	}
}

void CGameObject::AddComponent(COMPONENT_TYPE _type)
{
	if(nullptr == m_components[_type])
	{
		switch (_type)
		{
		case TRANSFORM: 
			m_components[_type] = new CTransform; 
			m_components[_type]->SetOwner(this);
			break;
		case MOVEMENT: 
			m_components[_type] = new CMovement; 
			m_components[_type]->SetOwner(this);
			break;
		case RENDER: 
			m_components[_type] = new CRenderComponent; 
			m_components[_type]->SetOwner(this);
			break;
		default: assert(nullptr); break;
		}
	}
}

void CGameObject::Init()
{
	for (int i = 0; i < COMPONENT_TYPE_END; ++i)
	{
		if (nullptr != m_components[i])
		{
			m_components[i]->Init();
		}
	}
}

void CGameObject::Tick()
{
	for (int i = 0; i < COMPONENT_TYPE_END; ++i)
	{
		if (nullptr != m_components[i])
		{
			m_components[i]->Tick();
		}
	}
}

void CGameObject::Destroy()
{
	m_IsDead = true; // 다음 프레임에서 죽어용
}