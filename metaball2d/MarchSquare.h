#include <vector>  

#include <functional>

#include "glm\glm.hpp"  

glm::vec3 interp(glm::vec3 const& p1, glm::vec3 const& p2, float v1, float v2);

class MarchSquare {  
 // given an equation(for the screen), and 4 points from the square(on the screen)  

 // solve for all 4 points wrt the equation.  

 // lying on the equation = 0 (on the equation)  
 // lying outside the equation (-1)  
 // lying inside the equation (1)  

 enum CORNER : char {  
   TOPLEFT = 0,  
   TOPRIGHT = 1,  
   BOTLEFT = 2,  
   BOTRIGHT = 3  
 };  

 enum SIDE : char {  
   TOP = 0,  
   LEFT = 1,  
   RIGHT = 2,  
   BOTTOM = 3  
 };  

 enum CORNER3D : char {
    FRONTTOPLEFT = 0,
    FRONTTOPRIGHT = 1,
    FRONTBOTLEFT = 2,
    FRONTBOTRIGHT = 3,
    BACKTOPLEFT = 4,
    BACKTOPRIGHT = 5,
    BACKBOTLEFT = 6,
    BACKBOTRIGHT = 7
 };

public:  
 glm::vec3 corners[4]; // top left, top right, bottom left, bottom right  
 glm::vec3 corner3D[8]; // for possible 3D extension

 /*float (*Equation)(glm::vec3 corners);  */

 static std::function<float(glm::vec3)> Equation;

 void GenerateLinePoints(std::vector<glm::vec3>& pointsContainer); // Added missing semicolon  
};