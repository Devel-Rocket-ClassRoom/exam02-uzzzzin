#pragma once

template <typename T>
class CSingleton
{
private:
	static T* m_inst;
	
public:
	static T* GetInst()
	{
		if (nullptr == m_inst)
			m_inst = new T;

		return m_inst;
	}

	static void Destroy()
	{
		if (nullptr != m_inst)
		{
			delete m_inst;
			m_inst = nullptr;
		}
	}

	CSingleton()
	{
		typedef void(*func) (void); // void 반환 타입의 void 인자를 갖는 함수 포인터를 들고 있고 , func라 칭함. 
		atexit((func)(&CSingleton::Destroy));

	}
	CSingleton(const CSingleton& _other) = delete; // 복사 생성 막음
	~CSingleton() {}
};

template <typename T>
T* CSingleton<T>::m_inst = nullptr;
