#include "ballistics.hpp"
#include <cmath>
#include <iostream>
#include <cstdlib>
   
    // Calculation functions 
   
    void AmmoSelect(char AmmoName[], char bombNames[][15], int& N)
    {
      for (int i = 0; i < 5; i++)
      {
        
      if(strcmp(AmmoName, bombNames[i]) == 0)
      {
        N = i;
        std::cout << "Ammo found: \n" << AmmoName << std::endl;
        return;
      }
   
      }
      std::cout << "Error: Unknown ammo type, please try again \n"  << std::endl;
    }
   
   void SpecSelect(float& Mass, float& Drag, float& Lift, float bombM[], float bombD[], float bombL[], int N)
    {
        Mass = bombM[N];
        Drag = bombD[N];
        Lift = bombL[N];
        
        std::cout << "Mass is " << Mass << "\n" << "Drag is "<< Drag << "\n" << "Lift is "<< Lift << std::endl;
    }
    
    
   
   void CalcPhi(float g, float Drag, float Mass, float Lift, float AttackSpeed, float zd, double& phi, double& a, double& b, double& c, double& p, double& q)
   {
    
    a = Drag * g * Mass - 2 * pow(Drag, 2) * Lift * AttackSpeed;
    b = -3*g*pow(Mass,2) + 3*Drag*Lift*Mass*AttackSpeed;
    c = 6*pow(Mass,2)*zd;
    
    std::cout << "a is " << a << " b is " << b << " c is " << c <<std::endl;
   
    p = -pow(b,2) / (3*pow(a,2));
    q = 2*pow(b,3) / (27*pow(a,3)) + c / a;
    
    double AcosArgument = (3*q / (2*p)) * sqrt(-3/p);
    
    if(AcosArgument < -1.0 || AcosArgument > 1.0)
    {
        std::cout << "Error: Value of phi is outside the correct range" << std::endl;
        phi = NAN;
        return;
    }
    
    phi = acos(AcosArgument);
    
    std::cout << "p is " << p << " q is " << q << " phi is " << phi <<std::endl;
    
   }
   
   void CalcFlightTime(double a, double b, double phi, double p, double& t)
   {
       
    t = 2*sqrt(-p/3) * cos( (phi + 4*M_PI) / 3 ) - b/(3*a);
    
    std::cout << "flight time is " << t << " seconds" << std::endl;
    
   }
   
   
   void CalcHorizontalDistance(double p, double q, double phi, float AttackSpeed, float Drag, float Lift, float Mass, float g, double t, double& h)
   {
       
       
    
    h = AttackSpeed*t - pow(t,2)*Drag*AttackSpeed/(2*Mass) + pow(t,3)*(6*Drag*g*Lift*Mass - 6*pow(Drag,2)*((pow(Lift,2)-1)*AttackSpeed))/(36*pow(Mass,2)) + pow(t,4)*(-6*pow(Drag,2)*g*Lift*(1+pow(Lift,2)+pow(Lift,4))*Mass + 3*pow(Drag,3)*pow(Lift,2)*(1+pow(Lift,2))*AttackSpeed + 6*pow(Drag,3)*pow(Lift,4)*(1+pow(Lift,2))*AttackSpeed  / ((36*(1+pow(Lift,2)))*(36*(1+pow(Lift,2)))*pow(Mass,3))) + pow(t,5)*((3*pow(Drag,3)*g*pow(Lift,3)*Mass - 3*pow(Drag,4)*pow(Lift,2)*(1+pow(Lift,2))*AttackSpeed) / (36*(1+pow(Lift,2))*pow(Mass,4)));
    
    std::cout << "Horizontal distance covered during flight is " << h << " meters" << std::endl;
    
    
    
   }
   
   void CalcDistance(float TargetX, float TargetY, float xd, float yd, double& ratio, double& xd_i, double& yd_i, double& h, float AccelerationPath, double& D, double& FireX, double& FireY)
    {
       
    D = sqrt((TargetX - xd)*(TargetX - xd) + (TargetY - yd)*(TargetY - yd));
    
    std::cout << "Distance from drone to target is " << D << " meters" << std::endl;
        
    }

    
    void Interpolation(float currentV, float SimTimeStep, float AttackSpeed, float AccelerationPath, double& TotalTime, float TargetX, float TargetY, float TargetVx, float TargetVy, float& PredictedX, float& PredictedY)
    {
    
    float Acceleration = pow(AttackSpeed, 2) / (2 * AccelerationPath);
    
    float V = 0;
    
    if (V < AttackSpeed) 
    {
    currentV += Acceleration * SimTimeStep;
    }
    
    PredictedX = TargetX + TargetVx * TotalTime;
    PredictedY = TargetY + TargetVy * TotalTime;
    }
    
    void PositionFind(double currentTime, float ArrayTimeSpan, float& TargetX, float& TargetY, float targetXInTime[5][60], float targetYInTime[5][60], int targetIndex)
    {
        
    int currentIndex = (int)floor(currentTime / ArrayTimeSpan) % 60;
    int nextIndex = (currentIndex + 1) % 60;
    float fraction = (currentTime - currentIndex * ArrayTimeSpan) / ArrayTimeSpan;
    
    TargetX = targetXInTime[targetIndex][currentIndex] + (targetXInTime[targetIndex][nextIndex] - targetXInTime[targetIndex][currentIndex]) * fraction;
    TargetY = targetYInTime[targetIndex][currentIndex] + (targetYInTime[targetIndex][nextIndex] - targetYInTime[targetIndex][currentIndex]) * fraction;
    
    }
    
    double EvaluateTarget(int targetIndex, float currentTime, float xd, float yd, float currentDir, float zd, float g, float Drag, float Mass, float Lift, float AttackSpeed, float AngularSpeed, float ArrayTimeSpan, float targetXInTime[5][60], float targetYInTime[5][60]) 
    {
        
    float TargetX, TargetY;
    
    PositionFind(currentTime, ArrayTimeSpan, TargetX, TargetY, targetXInTime, targetYInTime, targetIndex);
    
    double phi, a, b, c, p, q, t;
    
    CalcPhi(g, Drag, Mass, Lift, AttackSpeed, zd, phi, a, b, c, p, q);

    CalcFlightTime(a, b, phi, p, t);

    // Calculate Turn Time
    double angleToTarget = atan2(TargetY - yd, TargetX - xd);
    double diff = angleToTarget - currentDir;
    while(diff > M_PI) diff -= 2*M_PI;
    while(diff < -M_PI) diff += 2*M_PI;
    
    return (fabs(diff) / AngularSpeed) + t;
    }
    
    
    void FindTarget(double h, float TargetX, float TargetY, float xd, float yd, double& FireY, double& FireX, double& angleToTarget)
    {
    angleToTarget = atan2(TargetY - yd, TargetX - xd);
    FireX = TargetX - h * cos(angleToTarget);
    FireY = TargetY - h * sin(angleToTarget);

    std::cout << "Target is at: " << TargetX << ", " << TargetY << std::endl;
    std::cout << "Drone must drop at: " << FireX << ", " << FireY << std::endl;
    }
    
    
    void Check(double t, double h, double D)
    {
    if(t < 0 || h < 0 || D < 0)
    {
        std::cout << "Error: Incorrect calculations" << std::endl;
        std::cout << " horizontal distance is" << h << " Distance from drone to target is" << D << "Flight time is" << t << std::endl;
        
    }
    }
