#pragma once
#include <raylib.h>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <iostream>

struct Tile
{
	Tile(int _value);
	Tile();

	int getValue() { return value; }
	void setValue(int _value) { value = _value; }
	void doubleValue() { value *= 2; }

	Color getTileColor();

private:
	int value;
};