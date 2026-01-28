#include "MarchSquare.h"

std::function<float(glm::vec3)> MarchSquare::Equation;

void MarchSquare::GenerateLinePoints(std::vector<glm::vec3>& pointsContainer) {
  // Solve all points
     
  float solved[4]{};
  char bitset{ 0 };
  for (int i = 0; i < 4; ++i)
  {
    solved[i] = Equation(corners[i]);
    bitset = solved[i] < 0 ? (bitset & ~(1 << i)) : (bitset | (1 << i));
  }

  glm::vec3 evaldPoints[4]{};
  auto sideCheck = [&evaldPoints, &solved, this](CORNER c1, CORNER c2, char idx) {
    if ((solved[c1] > 0) != (solved[c2] > 0)) {
      evaldPoints[idx] = interp(corners[c1], corners[c2], solved[c1], solved[c2]);
    }
    };
  sideCheck(TOPLEFT, TOPRIGHT, 0); // TOP
  sideCheck(TOPLEFT, BOTLEFT, 1); // LEFT
  sideCheck(TOPRIGHT, BOTRIGHT, 2); // RIGHT
  sideCheck(BOTLEFT, BOTRIGHT, 3); // BOTTOM

  switch (bitset) {
  case(0x00): // All inside/outside, nothing to do here
  case(0x0F):
    break;
  case(0x01): // top, left
  case(0x0E):
    pointsContainer.push_back(evaldPoints[TOP]);
    pointsContainer.push_back(evaldPoints[LEFT]);
    break;
  case(0x02):
  case(0x0D):
    // top, right
    pointsContainer.push_back(evaldPoints[TOP]);
    pointsContainer.push_back(evaldPoints[RIGHT]);
    break;
  case(0x04):
  case(0x0B):
    // left, bottom
    pointsContainer.push_back(evaldPoints[LEFT]);
    pointsContainer.push_back(evaldPoints[BOTTOM]);
    break;
  case(0x08):
  case(0x07):
    // right, bottom
    pointsContainer.push_back(evaldPoints[RIGHT]);
    pointsContainer.push_back(evaldPoints[BOTTOM]);
    break;
  case(0x03):
  case(0x0C):
    // left, right
    pointsContainer.push_back(evaldPoints[LEFT]);
    pointsContainer.push_back(evaldPoints[RIGHT]);
    break;
  case(0x05):
  case(0x0A):
    // top, bottom
    pointsContainer.push_back(evaldPoints[TOP]);
    pointsContainer.push_back(evaldPoints[BOTTOM]);
    break;
  case(0x09): // Top left, Bottom right inside
              // Add TOP, RIGHT, then LEFT, BOTTOM
    pointsContainer.push_back(evaldPoints[TOP]);
    pointsContainer.push_back(evaldPoints[RIGHT]);
    pointsContainer.push_back(evaldPoints[LEFT]);
    pointsContainer.push_back(evaldPoints[BOTTOM]);
    break;
  case(0x06): // Top right, bottom left inside
              // Add TOP, LEFT, then RIGH, BOTTOM
    pointsContainer.push_back(evaldPoints[TOP]);
    pointsContainer.push_back(evaldPoints[LEFT]);
    pointsContainer.push_back(evaldPoints[RIGHT]);
    pointsContainer.push_back(evaldPoints[BOTTOM]);
    break;
  }
}

glm::vec3 interp(glm::vec3 const& p1, glm::vec3 const& p2, float v1, float v2)
{
  float valdist = std::abs(v1 - v2);
  float travelRatio = std::abs(v1) / valdist;
 

  return p1 + (p2 - p1) * travelRatio;
}
