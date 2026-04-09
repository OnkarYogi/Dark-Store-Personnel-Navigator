#pragma once
// ============================================================
//  data/CityData.h
//  Factory functions – one per supported city.
//  Each graph has 10 nodes, 15 edges, realistic km weights.
// ============================================================
#include "../models/Graph.h"

Graph buildPune();
Graph buildMumbai();
Graph buildDelhi();
Graph buildChennai();