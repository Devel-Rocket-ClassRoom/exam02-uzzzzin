#pragma once
#include "CSingleton.h"
class CRenderMgr :
    public CSingleton<CRenderMgr>
{
private:
    vector<CHAR_INFO>   m_backBuffer; // 콘솔창을 한 번에 찍는 셀 단위의 데이터를 모아두는 버퍼
    COORD               m_bufferSize; // BackBuffer 사이즈

public:
    void Tick();
    void Init();

public:
    void WriteToBackBuffer(tCellRenderData _data);
    void DrawTextToBuffer(int _x, int _y, const wstring& _text, WORD _color);
    COORD GetBackBufferSize() { return m_bufferSize; }

private: 
    // 백버퍼의 좌표로 들어온 값을 인덱스로 변환하는 함수
    inline int CellToIndex(Vec2 _pos); //{ return m_bufferSize.X * _pos.y + _pos.x; }
    

    void Present(); // backBuffer의 데이터를 console에 출력되는 Buffer로 최종적으로 옮김
    void Clear();
private:
    CRenderMgr();
    CRenderMgr(const CRenderMgr& _origin) = delete;
    ~CRenderMgr();

    friend class CSingleton<CRenderMgr>;
};

