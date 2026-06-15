#pragma once
#include "CGameObject.h"
class CBackGround :
    public CGameObject
{
private:
    vector<int> m_ColorDataFromFile;

public:
    virtual void Init() override;
    virtual void Tick() override;
    virtual void OnCollision(CGameObject* _colGO) override {}
    void LoadColorDataFromFile(const std::string& _filePath);

public:
    CBackGround();
    virtual ~CBackGround();
};

