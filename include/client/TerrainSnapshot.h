#pragma once

#include <cstdint>
#include "math/Matrix.h"

struct TerrainSnapshot{
    std::uint64_t step;
    Matrix<double> Context; 
	size_t levels;
};
