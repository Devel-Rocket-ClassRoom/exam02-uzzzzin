#pragma once
class CComponent
{
private:
	COMPONENT_TYPE	m_type;
	class CGameObject*	m_owner;

public:
	COMPONENT_TYPE GetComponentType() { return m_type; }
	void SetComponentType(COMPONENT_TYPE _type) { m_type = _type; }

	void SetOwner(class CGameObject* _owner) { m_owner = _owner; }
	class CGameObject* GetOwner() { return m_owner; }

	CComponent* GetComponent(COMPONENT_TYPE _type);

public:
	virtual void Init() = 0;
	virtual void Tick() = 0;

public:
	CComponent(COMPONENT_TYPE _type);
	virtual ~CComponent();
};

