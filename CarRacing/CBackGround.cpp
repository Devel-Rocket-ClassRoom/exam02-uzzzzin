#include "pch.h"
#include "CBackGround.h"
#include "CRenderMgr.h"
#include "CRenderComponent.h"

CBackGround::CBackGround()
	: CGameObject(OBJECT_DRAW_TYPE::BACKGROUND)
{
}

CBackGround::~CBackGround()
{
}

void CBackGround::Init()
{
	SetStateSize(UINT(BG_STATE_END));

	CGameObject::Init();

	// BG 데이터 가져오기
	string loadData = GET_RENDER->LoadFromFile(".\\data\\bg.txt");
	LoadColorDataFromFile(".\\data\\bg3.txt");

	int BackgroundCount = GET_RENDER->GetRenderFromFileStrSize();

	tCellRenderData desc;
	int curX = 0;
	int curY = 0;

	COORD bufferSize = CRenderMgr::GetInst()->GetBackBufferSize();
	for (int idx = 0; idx < BackgroundCount; ++idx)
	{
		curX = idx % bufferSize.X;
		curY = idx / bufferSize.X;

		desc = {Vec2(curX, curY), static_cast<WORD>(m_ColorDataFromFile[idx]) ,static_cast<wchar_t>(loadData[idx])};

		ADDRENDERDATA(BG_DEFAULT, desc);
	}

	SetCurState(BG_DEFAULT);
	GET_RENDER->SetRenderDir(MOVE_LEFT);
}

void CBackGround::Tick()
{
	CGameObject::Tick();
}

void CBackGround::LoadColorDataFromFile(const std::string& _filePath)
{
	std::ifstream InputFile(_filePath);

	// 파일 입력
	if (true == InputFile.is_open())
	{
		std::string FileTexts(
			(std::istreambuf_iterator<char>(InputFile)),
			std::istreambuf_iterator<char>());

		string loadColorData = FileTexts;
		COORD bufferSize = CRenderMgr::GetInst()->GetBackBufferSize();

		int prevEndIdx = 0;
		for (int i = 0; i < loadColorData.size(); ++i)
		{
			if ('\n' == loadColorData[i] || i == loadColorData.size() - 1)
			{
				string sub = loadColorData.substr(prevEndIdx, i - prevEndIdx);
				prevEndIdx = i+1;
				m_ColorDataFromFile.push_back(std::stoi(sub));
			}
		}
		InputFile.close();
	}
	else
	{
		assert(nullptr);
	}
}
