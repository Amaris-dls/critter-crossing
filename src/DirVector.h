#pragma once


struct DirVector
{
  // construction
  DirVector() = default;
  DirVector(float x_, float y_);
  DirVector(const DirVector& rhs);

  // operations
  DirVector operator*(float scalar) const;
  DirVector& operator=(const DirVector& rhs);
  void normalise();

  // data
  float x = 0;
  float y = 0;
};
