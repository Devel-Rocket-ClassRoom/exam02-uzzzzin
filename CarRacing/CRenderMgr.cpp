#include "pch.h"
#include "CRenderMgr.h"
#include "CGameSystemMgr.h"
#include "CProjectMgr.h"
#include "CLevelMgr.h"
#include "CLevel.h"
#include "CGameObject.h"

CRenderMgr::CRenderMgr()
	: m_bufferSize({180, 35})
{
	for (int row = 0; row < m_bufferSize.Y; ++row)
	{
		for (int col = 0; col < m_bufferSize.X; ++col)
		{
			// test용..
			CHAR_INFO desc = {};
			desc.Char.UnicodeChar = ' ';
			desc.Attributes;
			m_backBuffer.push_back(desc);
		}
	}
}

CRenderMgr::~CRenderMgr()
{	
}

void CRenderMgr::Init()
{

}

void CRenderMgr::WriteToBackBuffer(tCellRenderData _data)
{
	int idx = CellToIndex(_data.position);

	if (-1 == idx) 
		return; // 렌더링 진행 안 함

	m_backBuffer[idx].Attributes = _data.color;
	m_backBuffer[idx].Char.UnicodeChar = _data.data;
}

void CRenderMgr::Tick()
{
	// RenderMgr의 Tick이 한 프레임의 모든 과정의 제일 마지막 순서.
	Present();
}

inline int CRenderMgr::CellToIndex(Vec2 _pos)
{
	Vec2 vPos = _pos;

	// y 소숫점 변화 시 바뀌는 인덱스 때문에 반올림 int로 확실히 바꿔줌
	vPos.x = (int)round(_pos.x);
	vPos.y = (int)round(_pos.y);

	// 바운딩 처리
	// 벗어나면 아예 렌더링을 진행하지 않음
	if (vPos.x < 0 || vPos.x >= m_bufferSize.X-1)
		return -1;

	if (vPos.y < 0 || vPos.y >= m_bufferSize.Y-1)
		return -1;

	return m_bufferSize.X * vPos.y + vPos.x;
}

void CRenderMgr::Present()
{
	if(GAME_STATE::IN_GAME == CGameSystemMgr::GetInst()->GetGameState())
	{
		SMALL_RECT region = { 0,0, m_bufferSize.X - 1, m_bufferSize.Y - 1 };
		WriteConsoleOutputW(GetStdHandle(STD_OUTPUT_HANDLE), m_backBuffer.data(), m_bufferSize, { 0,0 }, &region);
		Clear();
	}
	else if (GAME_STATE::GAME_OVER == CGameSystemMgr::GetInst()->GetGameState())
	{
		for (int i = 0; i < m_bufferSize.X * m_bufferSize.Y; ++i)
		{
			// test용..
			CHAR_INFO desc = {};
			desc.Char.UnicodeChar = ' ';
			desc.Attributes = FG_BLACK | BG_BLACK;
			m_backBuffer.push_back(desc);
		}

		DrawTextToBuffer(70, 15, L"GAME OVER", FG_ORANGE);
		SMALL_RECT region = { 0,0, m_bufferSize.X - 1, m_bufferSize.Y - 1 };
		WriteConsoleOutputW(GetStdHandle(STD_OUTPUT_HANDLE), m_backBuffer.data(), m_bufferSize, { 0,0 }, &region);
		CProjectMgr::GetInst()->SetIsRunGame(false);
	}
	else if (GAME_STATE::GAME_WIN == CGameSystemMgr::GetInst()->GetGameState())
	{
		for (int i = 0; i < m_bufferSize.X * m_bufferSize.Y; ++i)
		{
			// test용..
			CHAR_INFO desc = {};
			desc.Char.UnicodeChar = ' ';
			desc.Attributes = FG_BLACK | BG_BLACK;
			m_backBuffer.push_back(desc);
		}

		DrawTextToBuffer(70, 15, L"GAME WIN!!!!", FG_ORANGE);
		SMALL_RECT region = { 0,0, m_bufferSize.X - 1, m_bufferSize.Y - 1 };
		WriteConsoleOutputW(GetStdHandle(STD_OUTPUT_HANDLE), m_backBuffer.data(), m_bufferSize, { 0,0 }, &region);
		CProjectMgr::GetInst()->SetIsRunGame(false);
	}

}

void CRenderMgr::Clear()
{
	m_backBuffer.clear();

	for (int i = 0; i < m_bufferSize.X * m_bufferSize.Y; ++i)
	{
		// test용..
		CHAR_INFO desc = {};
		desc.Char.UnicodeChar = ' ';
		desc.Attributes;
		m_backBuffer.push_back(desc);
	}
}

void CRenderMgr::DrawTextToBuffer(int _x, int _y, const wstring& _text, WORD _color)
{
	for (int i = 0; i < _text.length(); ++i)
	{
		int x = _x + i;
		int y = _y;

		if (x < 0 || x >= m_bufferSize.X || y < 0 || y >= m_bufferSize.Y)
			continue;

		int idx = y * m_bufferSize.X + x;

		m_backBuffer[idx].Char.UnicodeChar = _text[i];
		m_backBuffer[idx].Attributes = _color;
	}
}