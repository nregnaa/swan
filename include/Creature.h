#pragma once

#include <iostream>
#include <math/DenseTensor.h>

struct Creature{
	DenseTensor<float, 3> direction;
	bool alive;
}
