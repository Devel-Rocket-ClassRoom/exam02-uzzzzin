#pragma once
#include "CSingleton.h"

class CLevelMgr
	: public CSingleton<CLevelMgr>
{
private:
	class CLevel* m_curLevel;

public:
	void ChangeLevel(CLevel* _nextLevel);
	CLevel* GetCurLevel() { return m_curLevel; }

public:
	void Init();
	void Tick();

private:
	CLevelMgr();
	CLevelMgr(const CLevelMgr& _origin) = delete; // 복사 생성 막음
	~CLevelMgr();

	friend class CSingleton<CLevelMgr>;
};

