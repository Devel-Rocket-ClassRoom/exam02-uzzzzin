#pragma once

struct Vec2
{
public:
	float x;
	float y;


public:
	float Distance(Vec2 _Other)
	{
		return sqrtf(powf(x - _Other.x, 2) + powf(y - _Other.y, 2));
	}

	float Length()
	{
		return sqrtf(x * x + y * y);
	}

	Vec2& Normalize()
	{
		float f = Length();
		x /= f;
		y /= f;

		//assert(f);

		return *this;
	}

	Vec2 operator + (Vec2 _Other) const
	{
		return Vec2(x + _Other.x, y + _Other.y);
	}

	void operator += (Vec2 _Other)
	{
		x += _Other.x;
		y += _Other.y;
	}

	Vec2 operator + (float _f) const
	{
		return Vec2(x + _f, y + _f);
	}

	Vec2 operator += (float _f)
	{
		x += _f;
		y += _f;
	}


	Vec2 operator -()
	{
		return Vec2(-x, -y);
	}


	Vec2 operator - (Vec2 _Other) const
	{
		return Vec2(x - _Other.x, y - _Other.y);
	}

	Vec2 operator - (float _f) const
	{
		return Vec2(x - _f, y - _f);
	}

	void operator -=(float _f)
	{
		x -= _f;
		y -= _f;
	}

	void operator -=(Vec2 _v)
	{
		x -= _v.x;
		y -= _v.y;
	}


	Vec2 operator * (Vec2 _Other) const
	{
		return Vec2(x * _Other.x, y * _Other.y);
	}

	Vec2 operator * (float _f) const
	{
		return Vec2(x * _f, y * _f);
	}

	void operator *= (float _f)
	{
		x *= _f;
		y *= _f;
	}

	Vec2 operator / (Vec2 _Other) const
	{
		assert(_Other.x);
		assert(_Other.y);

		return Vec2(x / _Other.x, y / _Other.y);
	}

	Vec2 operator / (float _f) const
	{
		assert(_f);
		return Vec2(x / _f, y / _f);
	}

	bool operator ==(Vec2 _v)
	{
		return this->x == _v.x && this->y && _v.y;
	}

	bool operator !=(Vec2 _v) {
		return !this->operator==(_v);
	}

	void operator /= (float _f)
	{
		assert(_f);

		x /= _f;
		y /= _f;
	}


	bool IsZero()
	{
		if (x == 0.f && y == 0.f)
			return true;
		return false;
	}

public:
	Vec2()
		: x(0.f)
		, y(0.f)
	{
	}

	Vec2(float _x, float _y)
		: x(_x), y(_y)
	{
	}

	Vec2(int _x, int _y)
		: x((float)_x), y((float)_y)
	{
	}

	Vec2(UINT _x, UINT _y)
		: x((float)_x), y((float)_y)
	{
	}

	Vec2(POINT _pt)
		: x((float)_pt.x)
		, y((float)_pt.y)
	{
	}
};

struct tCellRenderData
{
	Vec2	position;	// 해당 Cell의 좌표 (Console에 찍혀질 위치)
	WORD	color;		// 해당 Cell의 색상 (색 조합됨, 비트 플래그 이용)
	wchar_t	data;		// 해당 Cell의 출력되는 문자 데이터

	tCellRenderData() {}
	tCellRenderData(Vec2 _pos, CHAR_INFO _colorAndData)
		: position(_pos)
	{
		CHAR_INFO desc = {};
		desc.Attributes = _colorAndData.Attributes;
		desc.Char.UnicodeChar = _colorAndData.Char.UnicodeChar;
	}

	tCellRenderData(Vec2 _pos, WORD _color, wchar_t _data)
		: position(_pos), color(_color), data(_data)
	{
	}
};

struct tEventType
{
	EVENT_TYPE	eventType;
	UINT_PTR	param0;
	UINT_PTR	param1;
};