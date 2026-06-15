#include "pch.h"

#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>

#include "CProjectMgr.h"
#include "CKeyMgr.h"
#include "CLevelMgr.h"

void SettingConsole();
BOOL WINAPI ConsoleCtrlHandler(DWORD ctrlType);

int main()
{
    // 메모리 누수 잡기
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    // 콘솔창 X 버튼
    SetConsoleCtrlHandler(ConsoleCtrlHandler, true);
    SettingConsole();

    // 랜덤
    srand(time(0));

    // 프로젝트 초기화
    CProjectMgr::GetInst()->Init();

    // 매 프레임 Tick
    while (true)
    {
        if(KEY_PRESSED(KEY::ENTER))
            CProjectMgr::GetInst()->SetIsRunGame(false);

        if (false == CProjectMgr::GetInst()->GetIsRunGame())
            break;

        CProjectMgr::GetInst()->Tick();
    }
    
    return 0;
}

void SettingConsole()
{
    SetConsoleTitle(TEXT("FISH GAME")); 
}

BOOL WINAPI ConsoleCtrlHandler(DWORD ctrlType)
{
    switch (ctrlType)
    {
    case CTRL_CLOSE_EVENT:
        // 콘솔창 X 버튼 눌림
        CProjectMgr::GetInst()->SetIsRunGame(false);
        return TRUE;

    }
    return FALSE;
}
