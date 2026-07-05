
#include <cstring>
#ifndef BALLISTICS_HPP
#define BALLISTICS_HPP

void InputFile(float& xd, float& yd, float& zd, float& InitialDir, float& AttackSpeed, float& AccelerationPath, char AmmoName[], float& ArrayTimeSpan, float& SimTimeStep, float& HitRadius, float& AngularSpeed, float& TurnThreshold);
void AmmoSelect(char AmmoName[], char bombNames[][15], int& N);
void SpecSelect(float& Mass, float& Drag, float& Lift, float bombM[], float bombD[], float bombL[], int N);
void TargetFile(float targetXInTime[5][60], float targetYInTime[5][60]);
void CalcPhi(float g, float Drag, float Mass, float Lift, float AttackSpeed, float zd, double& phi, double& a, double& b, double& c, double& p, double& q);
void CalcFlightTime(double a, double b, double phi, double p, double& t);
void CalcHorizontalDistance(double p, double q, double phi, float AttackSpeed, float Drag, float Lift, float Mass, float g, double t, double& h);
void CalcDistance(float TargetX, float TargetY, float xd, float yd, double& ratio, double& xd_i, double& yd_i, double& h, float AccelerationPath, double& D, double& FireX, double& FireY);
   
void FindTarget(double h, float TargetX, float TargetY, float xd, float yd, double& FireY, double& FireX, double& angleToTarget);
   
void PositionFind(double currentTime, float ArrayTimeSpan, float& TargetX, float& TargetY, float targetXInTime[5][60], float targetYInTime[5][60], int targetIndex);
void Interpolation(float currentV, float SimTimeStep, float AttackSpeed, float AccelerationPath, double& TotalTime, float TargetX, float TargetY, float TargetVx, float TargetVy, float& PredictedX, float& PredictedY);
   
double EvaluateTarget(int targetIndex, float currentTime, float xd, float yd, float currentDir, float zd, float g, float Drag, float Mass, float Lift, float AttackSpeed, float AngularSpeed, float ArrayTimeSpan, float targetXInTime[5][60], float targetYInTime[5][60]);
   
void Check(double t, double h, double D);
   
void OutputFile(int StepCount, float HistoryX[], float HistoryY[], float HistoryDir[], int HistoryState[], int HistoryTarget[]);

#endif
