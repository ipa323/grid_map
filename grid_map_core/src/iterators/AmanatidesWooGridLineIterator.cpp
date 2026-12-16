#include "grid_map_core/iterators/AmanatidesWooGridLineIterator.hpp"
#include <iostream>
#include <limits>

#include "grid_map_core/GridMapMath.hpp"

namespace grid_map
{

AmanatidesWooGridLineIterator::AmanatidesWooGridLineIterator(
  const grid_map::GridMap & gridMap, const Position & start,
  const Position & end)
{
  // Convert the start position from world coordinates to fractional grid coordinates
  double startGridX = (gridMap.getPosition().x() + gridMap.getLength().x() / 2.0 - start.x())
      / gridMap.getResolution();
  double startGridY = (gridMap.getPosition().y() + gridMap.getLength().y() / 2.0 - start.y())
      / gridMap.getResolution();

  // Keep only the fractional part, i.e. the start's position within its cell in the range [0,1)
  startDifferenceX_ = startGridX - std::floor(startGridX);
  startDifferenceY_ = startGridY - std::floor(startGridY);

  Index startIndex, endIndex;
  if (getIndexLimitedToMapRange(gridMap, start, end, startIndex) &&
    getIndexLimitedToMapRange(gridMap, end, start, endIndex))
  {
    initialize(gridMap, startIndex, endIndex);
  } else {
    throw std::invalid_argument("Failed to construct AmanatidesWooGridLineIterator.");
  }
}

AmanatidesWooGridLineIterator::AmanatidesWooGridLineIterator(
  const grid_map::GridMap & gridMap, const Index & start,
  const Index & end)
{
  // Iterate from the start index to the end index, assuming the line starts
  // and ends at the center of each cell.
  startDifferenceX_ = 0.5;
  startDifferenceY_ = 0.5;
  initialize(gridMap, start, end);
}

AmanatidesWooGridLineIterator & AmanatidesWooGridLineIterator::operator=(const AmanatidesWooGridLineIterator & other)
{
  index_ = other.index_;
  start_ = other.start_;
  end_ = other.end_;
  startDifferenceX_ = other.startDifferenceX_;
  startDifferenceY_ = other.startDifferenceY_;
  unwrappedIndex_ = other.unwrappedIndex_;
  unwrappedStart_ = other.unwrappedStart_;
  unwrappedEnd_ = other.unwrappedEnd_;
  indexIncrementDirection_ = other.indexIncrementDirection_;
  tDeltaX_ = other.tDeltaX_;
  tDeltaY_ = other.tDeltaY_;
  tMaxX_ = other.tMaxX_;
  tMaxY_ = other.tMaxY_;
  entryT_ = other.entryT_;
  mapLength_ = other.mapLength_;
  mapPosition_ = other.mapPosition_;
  resolution_ = other.resolution_;
  bufferSize_ = other.bufferSize_;
  bufferStartIndex_ = other.bufferStartIndex_;
  return *this;
}

bool AmanatidesWooGridLineIterator::operator!=(const AmanatidesWooGridLineIterator & other) const
{
  return (index_ != other.index_).any();
}

const Index & AmanatidesWooGridLineIterator::operator*() const
{
  return index_;
}

AmanatidesWooGridLineIterator & AmanatidesWooGridLineIterator::operator++()
{
  // Store the t as the entry t of the cell we are about to move to.
  // If entryT_ >= 1.0, the iterator has reached the endpoint
  entryT_ = std::min(tMaxX_, tMaxY_);
  if (tMaxX_ < tMaxY_)
  {
    unwrappedIndex_.x() += indexIncrementDirection_.x();
    tMaxX_ += tDeltaX_;
  }
  else if (tMaxY_ < tMaxX_)
  {
    unwrappedIndex_.y() += indexIncrementDirection_.y();
    tMaxY_ += tDeltaY_;
  }
  else
  {
    // Exact corner crossing.
    unwrappedIndex_.x() += indexIncrementDirection_.x();
    unwrappedIndex_.y() += indexIncrementDirection_.y();
    tMaxX_ += tDeltaX_;
    tMaxY_ += tDeltaY_;
  }
  // Convert the unwrapped/global index back to the actual buffer index.
  index_ =getBufferIndexFromIndex(unwrappedIndex_, bufferSize_, bufferStartIndex_);
  return *this;
}

bool AmanatidesWooGridLineIterator::isPastEnd() const
{
  const bool pastX = (indexIncrementDirection_.x() > 0 && unwrappedIndex_.x() > unwrappedEnd_.x()) || (indexIncrementDirection_.x() < 0 && unwrappedIndex_.x() < unwrappedEnd_.x());
  const bool pastY = (indexIncrementDirection_.y() > 0 && unwrappedIndex_.y() > unwrappedEnd_.y()) || (indexIncrementDirection_.y() < 0 && unwrappedIndex_.y() < unwrappedEnd_.y());
  const bool pastT = entryT_ >= 1.0;
  return pastX || pastY || pastT;
}

bool AmanatidesWooGridLineIterator::initialize(
  const grid_map::GridMap & gridMap, const Index & start,
  const Index & end)
{
  start_ = start;
  end_ = end;
  mapLength_ = gridMap.getLength();
  mapPosition_ = gridMap.getPosition();
  resolution_ = gridMap.getResolution();
  bufferSize_ = gridMap.getSize();
  bufferStartIndex_ = gridMap.getStartIndex();
  entryT_ = 0.0;
  initializeIterationParameters();
  return true;
}

bool AmanatidesWooGridLineIterator::getIndexLimitedToMapRange(
  const grid_map::GridMap & gridMap,
  const Position & start, const Position & end,
  Index & index)
{
  Vector direction = (end - start).normalized();
  Position newStart = start;
  while (!gridMap.getIndex(newStart, index)) {
    newStart += (gridMap.getResolution() - std::numeric_limits<double>::epsilon()) * direction;
    if ((end - newStart).norm() <
      gridMap.getResolution() - std::numeric_limits<double>::epsilon())
    {
      return false;
    }
  }
  return true;
}

void AmanatidesWooGridLineIterator::initializeIterationParameters()
{
  unwrappedStart_ = getIndexFromBufferIndex(start_, bufferSize_, bufferStartIndex_);
  unwrappedEnd_ = getIndexFromBufferIndex(end_, bufferSize_, bufferStartIndex_);
  unwrappedIndex_ = unwrappedStart_;
  index_ = start_;

  // Extract the grid index increment directions
  const Index deltaIndex = unwrappedEnd_ - unwrappedStart_;

  // Calculate in grid indices the normalised step to reach the next cell
  tDeltaX_ = deltaIndex.x() != 0
            ? 1.0 / std::abs(static_cast<double>(deltaIndex.x()))
            : std::numeric_limits<float>::infinity();
  tDeltaY_ = deltaIndex.y() != 0
            ? 1.0 / std::abs(static_cast<double>(deltaIndex.y()))
            : std::numeric_limits<float>::infinity();

  // Define index increment direction
  if (deltaIndex.x() > 0)
  {
    indexIncrementDirection_.x() = 1.0;
    tMaxX_ = (1.0 - startDifferenceX_) * tDeltaX_;
  }
  else if (deltaIndex.x() < 0)
  {
    indexIncrementDirection_.x() = - 1.0;
    tMaxX_ = startDifferenceX_ * tDeltaX_;
  }
  else
  {
    indexIncrementDirection_.x() = 0.0;
    tMaxX_ = std::numeric_limits<float>::infinity();
  }
  if (deltaIndex.y() > 0)
  {
    indexIncrementDirection_.y() = 1.0;
    tMaxY_ = (1.0 - startDifferenceY_) * tDeltaY_;
  }
  else if (deltaIndex.y() < 0)
  {
    indexIncrementDirection_.y() = - 1.0;
    tMaxY_ = startDifferenceY_ * tDeltaY_;
  }
  else
  {
    indexIncrementDirection_.y() = 0.0;
    tMaxY_ = std::numeric_limits<float>::infinity();
  }
}
}  // namespace grid_map
