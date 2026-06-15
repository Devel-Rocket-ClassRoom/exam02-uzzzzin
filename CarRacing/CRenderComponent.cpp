#include "pch.h"
#include "CRenderComponent.h"
#include "CRenderMgr.h"
#include "CGameObject.h"
#include "CTransform.h"

CRenderComponent::CRenderComponent()
	: CComponent(COMPONENT_TYPE::RENDER)
	, m_renderDir(MOVE_LEFT)
{
}

CRenderComponent::~CRenderComponent()
{
}

void CRenderComponent::Init()
{
	//! 2.
	// 왼쪽, 오른쪽 따로 렌더 데이터를 만들어야 하기 때문
	m_renderData.resize( GetOwner()->GetStateSize()* 2);
}

void CRenderComponent::Tick()
{
	// RenderComponent의 tick에서
	// RenderMgr가 가진 BackBuffer에게 RenderData를 넘겨준다
	// 뭘 넘겨주냐면.. ... 현재 렌더 State에 해당하는 RenderData를..

	// 현재 State enum값 int로 가져오기
	int curState = std::visit([](auto&& state) { return static_cast<int>(state);}, GetOwner()->GetCurState());

	// 움직이는 방향에 따라
	// LEFT : m_renderData[0~state_enum_end][]
	// RIGHT : m_renderData[state_enum_end~state_enum_end*2-1]
	Vec2 curPos = GET_TRANSFORM->GetPos();
	if( MOVE_DIR::MOVE_LEFT & m_renderDir)
	{
		for (int i = 0; i < m_renderData[curState].size(); ++i)
		{
			// Transform에 담긴 Pos의 offser 좌표로 값이 들어와 있어서
			// 현재 Pos에 적용시켜 다시 보내줌
			tCellRenderData copyData = m_renderData[curState][i];
			copyData.position += curPos;
			CRenderMgr::GetInst()->WriteToBackBuffer(copyData);
		}
	}
	else if (MOVE_DIR::MOVE_RIGHT & m_renderDir)
	{
		for (int i = 0; i < m_renderData[curState + m_renderData.size() / 2].size(); ++i)
		{
			// Transform에 담긴 Pos의 offser 좌표로 값이 들어와 있어서
			// 현재 Pos에 적용시켜 다시 보내줌
			tCellRenderData copyData = m_renderData[curState + m_renderData.size()/2][i];
			copyData.position += curPos;
			CRenderMgr::GetInst()->WriteToBackBuffer(copyData);
		}
	}
}

string CRenderComponent::LoadFromFile(const std::string& _filePath)
{
	std::ifstream InputFile(_filePath);

	// 파일 입력
	if (true == InputFile.is_open())
	{
		std::string FileTexts(
			(std::istreambuf_iterator<char>(InputFile)),
			std::istreambuf_iterator<char>());

		m_RenderDataFromFile = FileTexts;
		//std::cout << FileTexts << std::endl;
		InputFile.close();
		return m_RenderDataFromFile;
	}
	else
	{
		//assert(nullptr);
		return string{};
	}
}