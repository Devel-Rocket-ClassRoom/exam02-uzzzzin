#pragma once
#include "CSingleton.h"

struct tKeyData
{
    KEY			eKey;
    KEY_STATE	eState;
    bool		bPressed;
};

class CKeyMgr :
    public CSingleton<CKeyMgr>
{
private:
    vector<tKeyData>	m_vecKeyData;

public:
    KEY_STATE GetKeyState(KEY _Key) { return m_vecKeyData[_Key].eState; }

public:
    // 키 매핑 진행
    void Init();
    void Tick();

private:
    CKeyMgr() {}
    CKeyMgr(const CKeyMgr& _origin) = delete;
    ~CKeyMgr() {}

    friend class CSingleton<CKeyMgr>;
};