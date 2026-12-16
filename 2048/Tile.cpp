#include "Tile.h"

Tile::Tile(int _value)
{
	value = _value;
}

Tile::Tile()
{
	value = 0;
}



Color Tile::getTileColor()
{
	//Each tile has it's own colour, these are RGB values for them
	switch (value) {
	case 2:    return Color { 238, 228, 218, 255 }; //#EEE4DA
	case 4:    return Color { 237, 224, 200, 255 }; //#EDE0C8
	case 8:    return Color { 242, 177, 121, 255 }; //#F2B179
	case 16:   return Color { 245, 149, 99, 255 }; //#F59563
	case 32:   return Color { 246, 124, 95, 255 }; //#F67C5F
	case 64:   return Color { 246, 94, 59, 255 }; //#F65E3B
	case 128:  return Color { 237, 207, 114, 255 }; //#EDCF72
	case 256:  return Color { 237, 204, 97, 255 }; //#EDCC61
	case 512:  return Color { 237, 200, 80, 255 }; //#EDC850
	case 1024: return Color { 237, 197, 063, 255 }; //#EDC53F
	case 2048: return Color { 237, 194, 046, 255 }; //#EDC22E
	case 4096: return Color{ 112, 179, 149, 255 }; //70B395
	default:   return Color { 060, 58, 050, 255 }; //#3C3A32 for >2048 or unknown
	}
}
