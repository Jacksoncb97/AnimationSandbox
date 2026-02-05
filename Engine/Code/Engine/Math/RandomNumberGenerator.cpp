#include "RandomNumberGenerator.hpp"
#include <stdlib.h>

int RandomNumberGenerator::RollRandomIntLessThan(int maxNotInclusive)
{
	return (rand() % maxNotInclusive);
}

int RandomNumberGenerator::RollRandomIntInRange(int minInclusive, int maxInclusive)
{
	return (rand() % (maxInclusive + 1 - minInclusive) + minInclusive);
}

float RandomNumberGenerator::RollRandomFloatZeroToOne()
{
	return (static_cast<float>(rand())/static_cast<float>(RAND_MAX));
}

float RandomNumberGenerator::RollRandomFloatInRange(float minInclusive, float maxInclusive)
{
	return (minInclusive + (RollRandomFloatZeroToOne() * (maxInclusive - minInclusive)));
}
