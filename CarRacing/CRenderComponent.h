#pragma once
#include "CComponent.h"
class CRenderComponent :
    public CComponent
{
private:
    int     m_renderDir; // 어느 방향이었는지 저장하는 renderDir. 좌,우만 해당됨 (transform의 MoveDir과는 다름)
    vector<vector<tCellRenderData>> m_renderData; // 해당 벡터의 인덱스는 GO의 State의 Enum과 연결되어있음
    
    string m_RenderDataFromFile; // 파일로부터 불러온 렌더 데이터 텍스트를 저장
public:
    // (Init용 함수)해당 벡터의 인덱스(GO State Enum값)에, 렌더 데이터가 모여있는 벡터를 넣겠다
    inline void AddRenderData(UINT _state, tCellRenderData _data) { m_renderData[_state].push_back(_data); }
    inline void AddRenderData(UINT _state, Vec2 _pos, CHAR_INFO _colorAndData){ m_renderData[_state].push_back(tCellRenderData(_pos, _colorAndData)); }
    inline void AddRenderData(UINT _state, Vec2 _pos, WORD _color, wchar_t _data){ m_renderData[_state].push_back(tCellRenderData(_pos, _color, _data)); }

    const vector<tCellRenderData>& GetRenderData(UINT _state) { return m_renderData[_state]; }
    const vector<vector<tCellRenderData>>& GetAllRenderData() { return m_renderData; }
    void SetRenderData(vector<vector<tCellRenderData>> _data) { m_renderData = _data; }


    void SetRenderDir(int _dir) { m_renderDir = _dir; }
    int GetRenderDir() { return m_renderDir; }

    int GetRenderFromFileStrSize() { return m_RenderDataFromFile.size(); }
public:
    string LoadFromFile(const std::string& _filePath);
    void WriteToFile(const std::string& _filePath) {}


    virtual void Tick() override;
    virtual void Init() override;

public:
    CRenderComponent();
    ~CRenderComponent();
};

