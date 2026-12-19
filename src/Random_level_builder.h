#pragma once
#include "Level_data.h"
#include "Random_generator.h"
#include "Status_catalog.h"

Level_data build_random_level(int index, Random_generator& random_generator, const Status_catalog& catalog);
