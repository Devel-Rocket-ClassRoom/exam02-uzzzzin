#include "pch.h"
#include "CKeyMgr.h"

int g_KeySync[KEY::KEY_END] =
{
	VK_LEFT, VK_RIGHT, VK_UP, VK_DOWN, VK_RETURN
};

void CKeyMgr::Init()
{
	m_vecKeyData.reserve(KEY::KEY_END);

	for (UINT i = 0; i < KEY_END; ++i)
	{
		m_vecKeyData.push_back(tKeyData{ (KEY)i, NONE, false });
	}

}
void CKeyMgr::Tick()
{
	for (size_t i = 0; i < m_vecKeyData.size(); ++i)
	{
		if (GetAsyncKeyState(g_KeySync[m_vecKeyData[i].eKey]) & 0x8000)
		{
			// 이번 프레임에 해당 키가 눌려있다.
			if (m_vecKeyData[i].bPressed)
			{
				// 이전에도 눌려있었다 ==> 계속 눌림 상태
				m_vecKeyData[i].eState = PRESSED;
			}
			else
			{
				// 이전에는 눌려있지 않았다 ==> 막 눌림 상태
				m_vecKeyData[i].eState = TAP;
			}

			m_vecKeyData[i].bPressed = true;
		}
		else
		{
			// 이번 프레임에 해당키는 안 눌려 있다
			if (m_vecKeyData[i].bPressed)
			{
				// 이전 프레임에는 눌려 있었다 ==> 막 뗌
				m_vecKeyData[i].eState = RELEASED;
			}
			else
			{
				m_vecKeyData[i].eState = NONE;
			}

			m_vecKeyData[i].bPressed = false;
		}
	}
}
