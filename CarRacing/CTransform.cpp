#include "pch.h"
#include "CTransform.h"

CTransform::CTransform()
	: CComponent(COMPONENT_TYPE::TRANSFORM)
	, m_Dir(DIR_NONE)
	, m_prevDir(DIR_NONE)
{
}

CTransform::~CTransform()
{
}
void CTransform::Init()
{
}

void CTransform::Tick()
{
	// transform 딱히 할 게 없는 것 같기도..
}

