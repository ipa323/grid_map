/*
 * Copyright (c) 2026 Fraunhofer Institute for Manufacturing Engineering and Automation (IPA)
 * All rights reserved.
 * Unauthorized copying of this file, via any medium is strictly prohibited.
 * Proprietary and confidential.
 *
 * Name:       Tests for the Amanatides-Woo Grid Line Iterator
 * Author:     Natalia Melo Fernandez
 * Date:       26.11.2026
 */

// gtest
#include <gtest/gtest.h>

// Limits
#include <cfloat>

#include "grid_map_core/iterators/AmanatidesWooGridLineIterator.hpp"
#include "grid_map_core/GridMap.hpp"


TEST(AmanatidesWooGridLineIterator, DiagonalLineTest)
{
// Line traversal from (2.0, 2.5) to (1.0, -3.5).
// S = start cell; E = end cell; * = other traversed cells.
// y-direction increases to the left 
// x-direction increases upwards
//
// Iterate over cells only when the line passes through their interior. 
// 
//             0   1   2   3   4   5   6   7
//           +---+---+---+---+---+---+---+---+
//         0 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         1 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         2 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         3 |   | S | * | * | * |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         4 |   |   |   |   | * | * | * | E |
//           +---+---+---+---+---+---+---+---+
//         5 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         6 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         7 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         8 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         9 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//        10 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//
  grid_map::GridMap map({"types"});
  map.setGeometry(grid_map::Length(11.0, 8.0), 1.0, grid_map::Position(0.0, 0.0));

  EXPECT_NO_THROW(grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(2.0, 2.5), grid_map::Position(1.0, -3.5)));
  grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(2.0, 2.5), grid_map::Position(1.0, -3.5));
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(1, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(2, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(4, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0)); // 3
  EXPECT_EQ(4, (*iterator)(1)); // 5

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0)); // 3
  EXPECT_EQ(5, (*iterator)(1)); // 6

  ++iterator; 
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0)); //3
  EXPECT_EQ(6, (*iterator)(1)); // 7

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0));  
  EXPECT_EQ(7, (*iterator)(1));

  ++iterator;
  EXPECT_TRUE(iterator.isPastEnd());
}

TEST(AmanatidesWooGridLineIterator, PurelyHorizontalLine)
{
// Line traversal from (-4.0, 0.5) to (4.0, 0.5).
// S = start cell; E = end cell; * = other traversed cells.
// y-direction increases to the left 
// x-direction increases upwards
// 
//             0   1   2   3   4   5   6   7
//           +---+---+---+---+---+---+---+---+
//         0 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         1 |   |   |   | E |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         2 |   |   |   | * |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         3 |   |   |   | * |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         4 |   |   |   | * |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         5 |   |   |   | * |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         6 |   |   |   | * |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         7 |   |   |   | * |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         8 |   |   |   | * |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         9 |   |   |   | S |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//        10 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//
  grid_map::GridMap map({"types"});
  map.setGeometry(grid_map::Length(11.0, 8.0), 1.0, grid_map::Position(0.0, 0.0));

  EXPECT_NO_THROW(grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(-4.0, 0.5), grid_map::Position(4.0, 0.5)));
  grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(-4.0, 0.5), grid_map::Position(4.0, 0.5));
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(9, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(8, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(7, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(6, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(5, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator; 
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(2, (*iterator)(0));  
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(1, (*iterator)(0));  
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_TRUE(iterator.isPastEnd());
}

TEST(AmanatidesWooGridLineIterator, PurelyVerticalLine)
{
// Line traversal from (0.0, -1.5) to (0.0, 1.5).
// S = start cell; E = end cell; * = other traversed cells.
// y-direction increases to the left 
// x-direction increases upwards
//
//             0   1   2   3   4   5   6   7
//           +---+---+---+---+---+---+---+---+
//         0 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         1 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         2 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         3 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         4 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         5 |   |   | E | * | * | S |   |   |
//           +---+---+---+---+---+---+---+---+
//         6 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         7 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         8 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         9 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//        10 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//
  grid_map::GridMap map({"types"});
  map.setGeometry(grid_map::Length(11.0, 8.0), 1.0, grid_map::Position(0.0, 0.0));

  EXPECT_NO_THROW(grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(0.0, -1.5), grid_map::Position(0.0, 1.5)));
  grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(0.0, -1.5), grid_map::Position(0.0, 1.5));
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(5, (*iterator)(0));
  EXPECT_EQ(5, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(5, (*iterator)(0));
  EXPECT_EQ(4, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(5, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(5, (*iterator)(0));
  EXPECT_EQ(2, (*iterator)(1));

  ++iterator;
  EXPECT_TRUE(iterator.isPastEnd());
}

TEST(AmanatidesWooGridLineIterator, TraversalLineThroughCorners)
{
// Line traversal from (1.5, 1.5) to (-1.5, -1.5).
// S = start cell; E = end cell; * = other traversed cells.
// y-direction increases to the left 
// x-direction increases upwards
// 
// Cells touched only at the corners are not iterated over.
// i.e. (4,2), (3,3), (5,3), (4,4), (6,4), (5,5) are skipped
//
//             0   1   2   3   4   5   6   7
//           +---+---+---+---+---+---+---+---+
//         0 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         1 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         2 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         3 |   |   | S |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         4 |   |   |   | * |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         5 |   |   |   |   | * |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         6 |   |   |   |   |   | E |   |   |
//           +---+---+---+---+---+---+---+---+
//         7 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         8 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         9 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//
  grid_map::GridMap map({"types"});
  map.setGeometry(grid_map::Length(10.0, 8.0), 1.0, grid_map::Position(0.0, 0.0));

  EXPECT_NO_THROW(grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(1.5, 1.5), grid_map::Position(-1.5, -1.5)));
  grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(1.5, 1.5), grid_map::Position(-1.5, -1.5));
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(2, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(5, (*iterator)(0));
  EXPECT_EQ(4, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(6, (*iterator)(0));
  EXPECT_EQ(5, (*iterator)(1));

  ++iterator;
  EXPECT_TRUE(iterator.isPastEnd());
}

TEST(AmanatidesWooGridLineIterator, TraversalLineStartsAndEndsInTheBoundaryBetweenMultipleCells)
{
// Line traversal from (2.0, 2.0) to (-2.0, -2.0).
// S = start cell; E = end cell; * = other traversed cells.
// y-direction increases to the left 
// x-direction increases upwards
// 
//  Both endpoints lie on corners:
// - Start (2, 2): upper-left corner of cell (3,2).
// - End (-2,-2): lower-right corner of cell (6,5).
//
// Cells touched only at the corners or boundaries are not iterated over.
// Cells that touch the start point, i.e. (2,1), (3,1) and (2,2) are skipped.
// Cells that touch the end point, i.e. (6,6), (7,6), (7,5) are skipped
//
//             0   1   2   3   4   5   6   7
//           +---+---+---+---+---+---+---+---+
//         0 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         1 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         2 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         3 |   |   | S |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         4 |   |   |   | * |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         5 |   |   |   |   | * |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         6 |   |   |   |   |   | E |   |   |
//           +---+---+---+---+---+---+---+---+
//         7 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         8 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         9 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//

  grid_map::GridMap map({"types"});
  map.setGeometry(grid_map::Length(10.0, 8.0), 1.0, grid_map::Position(0.0, 0.0));

  EXPECT_NO_THROW(grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(2.0, 2.0), grid_map::Position(-2.0, -2.0)));
  grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(2.0, 2.0), grid_map::Position(-2.0, -2.0));
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(2, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(5, (*iterator)(0));
  EXPECT_EQ(4, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(6, (*iterator)(0));
  EXPECT_EQ(5, (*iterator)(1));

  ++iterator;
  EXPECT_TRUE(iterator.isPastEnd());
}

TEST(AmanatidesWooGridLineIterator, TraversalLineStartsAndEndsInTheBoundaryBetweenTwoCells)
{
// Line traversal from (1.5, 2.0) to (-1.5, -2.0).
// S = start cell; E = end cell; * = other traversed cells.
// y-direction increases to the left 
// x-direction increases upwards
// 
// - Start (1.5, 2): halfway along the boundary between cells (3, 1) and (3, 2).
// - End (-1.5,-2): halfway along the boundary between cells (6, 5) and (6, 6).
//
// Cells touched only at the corners or boundaries are not iterated over.
// Cell that touches the start point, i.e. (3,1) is skipped.
// Cell that touches the end point, i.e. (6,6) is skipped
//
//             0   1   2   3   4   5   6   7
//           +---+---+---+---+---+---+---+---+
//         0 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         1 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         2 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         3 |   |   | S |   |    |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         4 |   |   | * | * |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         5 |   |   |   |   | * | * |   |   |
//           +---+---+---+---+---+---+---+---+
//         6 |   |   |   |   |   | E |   |   |
//           +---+---+---+---+---+---+---+---+
//         7 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         8 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         9 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//

  grid_map::GridMap map({"types"});
  map.setGeometry(grid_map::Length(10.0, 8.0), 1.0, grid_map::Position(0.0, 0.0));

  EXPECT_NO_THROW(grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(1.5, 2.0), grid_map::Position(-1.5, -2.0)));
  grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(1.5, 2.0), grid_map::Position(-1.5, -2.0));
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(2, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0));
  EXPECT_EQ(2, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(5, (*iterator)(0));
  EXPECT_EQ(4, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(5, (*iterator)(0));
  EXPECT_EQ(5, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(6, (*iterator)(0));
  EXPECT_EQ(5, (*iterator)(1));

  ++iterator;
  EXPECT_TRUE(iterator.isPastEnd());
}

TEST(AmanatidesWooGridLineIterator, DiagonalLineTestWithDifferentResolution)
{
  grid_map::GridMap map({"types"});
  map.setGeometry(grid_map::Length(5.5, 4.0), 0.5, grid_map::Position(0.0, 0.0));


  EXPECT_NO_THROW(grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(1.0, 1.25), grid_map::Position(0.5, -1.75)));
  grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(1.0, 1.25), grid_map::Position(0.5, -1.75));
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(1, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(2, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(4, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0));
  EXPECT_EQ(4, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0));
  EXPECT_EQ(5, (*iterator)(1));

  ++iterator; 
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0));
  EXPECT_EQ(6, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0));  
  EXPECT_EQ(7, (*iterator)(1));

  ++iterator;
  EXPECT_TRUE(iterator.isPastEnd());
}

TEST(AmanatidesWooGridLineIterator, DiagonalLineTestUsingIndicesAsInputs)
{
// Line traversal from (2.0, 2.5) to (1.0, -3.5).
// S = start cell; E = end cell; * = other traversed cells.
// y-direction increases to the left 
// x-direction increases upwards
//
// Iterate over cells only when the line passes through their interior. 
// 
//             0   1   2   3   4   5   6   7
//           +---+---+---+---+---+---+---+---+
//         0 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         1 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         2 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         3 |   | S | * | * | * |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         4 |   |   |   |   | * | * | * | E |
//           +---+---+---+---+---+---+---+---+
//         5 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         6 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         7 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         8 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         9 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//        10 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//
  grid_map::GridMap map({"types"});
  map.setGeometry(grid_map::Length(11.0, 8.0), 1.0, grid_map::Position(0.0, 0.0));

  EXPECT_NO_THROW(grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Index(3, 1), grid_map::Index(4, 7)));
  grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Index(3, 1), grid_map::Index(4, 7));
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(1, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(2, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(3, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(3, (*iterator)(0));
  EXPECT_EQ(4, (*iterator)(1));

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0)); // 3
  EXPECT_EQ(4, (*iterator)(1)); // 5

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0)); // 3
  EXPECT_EQ(5, (*iterator)(1)); // 6

  ++iterator; 
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0)); //3
  EXPECT_EQ(6, (*iterator)(1)); // 7

  ++iterator;
  EXPECT_FALSE(iterator.isPastEnd());
  EXPECT_EQ(4, (*iterator)(0));  
  EXPECT_EQ(7, (*iterator)(1));

  ++iterator;
  EXPECT_TRUE(iterator.isPastEnd());
}

TEST(AmanatidesWooGridLineIterator, DiagonalLineTestCheckIsPastEndCondition)
{
// Verify that the iterator ends at cell (6, 5) and skips cell (7, 6),
// which touches the line only at its endpoint.
// 
// Line traversal from (1.5, 2.0) to (-1.5, -2.0).
// S = start cell; E = end cell; * = other traversed cells.
// y-direction increases to the left 
// x-direction increases upwards
// 
// - Start (1.5, 2): halfway along the boundary between cells (3, 1) and (3, 2).
// - End (-1.5,-2): halfway along the boundary between cells (6, 5) and (6, 6).
//
// Cells touched only at the corners or boundaries are not iterated over.
// Cell that touches the start point, i.e. (3,1) is skipped.
// Cell that touches the end point, i.e. (6,6) is skipped
//
//             0   1   2   3   4   5   6   7
//           +---+---+---+---+---+---+---+---+
//         0 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         1 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         2 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         3 |   |   | S |   |    |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         4 |   |   | * | * |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         5 |   |   |   |   | * | * |   |   |
//           +---+---+---+---+---+---+---+---+
//         6 |   |   |   |   |   | E |   |   |
//           +---+---+---+---+---+---+---+---+
//         7 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         8 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//         9 |   |   |   |   |   |   |   |   |
//           +---+---+---+---+---+---+---+---+
//

  grid_map::GridMap map({"types"});
  map.setGeometry(grid_map::Length(10.0, 8.0), 1.0, grid_map::Position(0.0, 0.0));

  grid_map::Index lastIndex;
  bool visited = false;

  for (grid_map::AmanatidesWooGridLineIterator iterator(map, grid_map::Position(1.5, 2.0), grid_map::Position(-1.5, -2.0)); !iterator.isPastEnd(); ++iterator) {
    lastIndex = *iterator;
    visited = true;
  }

  ASSERT_TRUE(visited);
  EXPECT_EQ(lastIndex.x(), 6);
  EXPECT_EQ(lastIndex.y(), 5);
}
