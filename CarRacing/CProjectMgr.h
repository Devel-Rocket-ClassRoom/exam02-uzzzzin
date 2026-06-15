#pragma once
#include "CSingleton.h"

class CProjectMgr
	: public CSingleton<CProjectMgr>
{
private:
	bool bIsRunGame; // false가 된다면 프로그램 종료

public:
	void SetIsRunGame(bool _b) { bIsRunGame = _b; }
	bool GetIsRunGame() { return bIsRunGame; }

public:
	void Init();
	void Tick();

private:
	CProjectMgr();
	CProjectMgr(const CProjectMgr& _origin) = delete;
	~CProjectMgr();

	friend class CSingleton<CProjectMgr>;
};

