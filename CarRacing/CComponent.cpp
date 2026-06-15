#include "pch.h"
#include "CComponent.h"
#include "CGameObject.h"

CComponent::CComponent(COMPONENT_TYPE _type)
{
}

CComponent::~CComponent()
{
}

CComponent* CComponent::GetComponent(COMPONENT_TYPE _type)
{ 
	return m_owner->GetComponent(_type); 
}