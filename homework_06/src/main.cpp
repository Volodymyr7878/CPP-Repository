#include "ballistics.hpp"
#include <iostream>
#include <fstream>
#include <cmath>
#include <cstring>

void InputFile(float& xd, float& yd, float& zd, float& InitialDir, float& AttackSpeed, float& AccelerationPath, char AmmoName[],
     float& ArrayTimeSpan, float& SimTimeStep, float& HitRadius, float& AngularSpeed, float& TurnThreshold);
void TargetFile(float targetXInTime[5][60], float targetYInTime[5][60]);
void OutputFile(int StepCount, float HistoryX[], float HistoryY[], float HistoryDir[], int HistoryState[], int HistoryTarget[]);

const int MaxSteps = 10000;
const float g = 9.81f;

int main(int argc, char** argv) 
{
    if (argc != 2) 
    {
        std::cerr << "usage: ballistics_cli <input_path>\n";
        return 1;
    }

    char bombNames[][15] = {"VOG-17", "M67", "RKG-3", "GLIDING-VOG", "GLIDING-RKG"};
    float bombM[] = {0.35f, 0.6f, 1.2f, 0.45f, 1.4f};
    float bombD[] = {0.07f, 0.10f, 0.10f, 0.10f, 0.10f};
    float bombL[] = {0.0f, 0.0f, 0.0f, 1.0f, 1.0f};

    // Variables
    float xd, yd, zd, InitialDir, AttackSpeed, AccelerationPath, ArrayTimeSpan, SimTimeStep, HitRadius, AngularSpeed, TurnThreshold;
    char AmmoName[32];
    
    float targetXInTime[5][60], targetYInTime[5][60];
    float HistoryX[MaxSteps], HistoryY[MaxSteps], HistoryDir[MaxSteps];
    int HistoryState[MaxSteps], HistoryTarget[MaxSteps];
    int StepCount = 0;

    // Read input
    InputFile(xd, yd, zd, InitialDir, AttackSpeed, AccelerationPath, AmmoName, ArrayTimeSpan, SimTimeStep, HitRadius, AngularSpeed, TurnThreshold);
    TargetFile(targetXInTime, targetYInTime);

    // Select ammo
    int N = 0;
    AmmoSelect(AmmoName, bombNames, N);
    float Mass = 0, Drag = 0, Lift = 0;
    SpecSelect(Mass, Drag, Lift, bombM, bombD, bombL, N);

    // Ballistics calculation for first target
    float currentTime = 0;
    int targetIndex = 0;
    float TargetX = 0, TargetY = 0;
    PositionFind(currentTime, ArrayTimeSpan, TargetX, TargetY, targetXInTime, targetYInTime, targetIndex);

    double phi = 0, a = 0, b = 0, c = 0, p = 0, q = 0;
    CalcPhi(g, Drag, Mass, Lift, AttackSpeed, zd, phi, a, b, c, p, q);

    double t = 0;
    CalcFlightTime(a, b, phi, p, t);

    double h = 0;
    CalcHorizontalDistance(p, q, phi, AttackSpeed, Drag, Lift, Mass, g, t, h);

    double ratio = 0, xd_i = 0, yd_i = 0, D = 0, FireX = 0, FireY = 0;
    CalcDistance(TargetX, TargetY, xd, yd, ratio, xd_i, yd_i, h, AccelerationPath, D, FireX, FireY);

    // Output
    std::cout << "Fire at: (" << FireX << ", " << FireY << ")\n";
    std::cout << "Flight time: " << t << " seconds\n";

    return 0;
}

    void InputFile(float& xd, float& yd, float& zd, float& InitialDir, float& AttackSpeed, float& AccelerationPath, char AmmoName[], float& ArrayTimeSpan, float& SimTimeStep, float& HitRadius, float& AngularSpeed, float& TurnThreshold)
    {

    std::ifstream inputFile("homework_06/data/input.txt"); //open file
    
    //Checking if the file opened correctly
    if(inputFile.fail())
    {
        std::cout << "Error: Could not open the input file" << std::endl;
        return;
    }
    
    inputFile >> xd >> yd >> zd >> InitialDir >> AttackSpeed >> AccelerationPath;
    inputFile.ignore();
    inputFile.getline(AmmoName, 32);
    inputFile >> ArrayTimeSpan >> SimTimeStep >> HitRadius >> AngularSpeed >> TurnThreshold;
    
    std::cout << "xd is " << xd << "\n" << "yd is "<< yd << "\n" << "zd is "<< zd << "\n" << "Initial direction is " << InitialDir << "\n" << "Attack speed is "<< AttackSpeed << "\n" << "Path of acceleration y is "<< AccelerationPath << "\n" << "Ammo type is "<< AmmoName << "\n" << "Array time span is " << ArrayTimeSpan << "\n" << "Simulation time step is " << SimTimeStep << "\n" << "Hit raius is " << HitRadius << "\n" << "Angular speed is " << AngularSpeed << "\n" << "Turn threshold is " << TurnThreshold << "\n" << std::endl;
    
    inputFile.close();
    }
    
    void TargetFile(float targetXInTime[5][60], float targetYInTime[5][60])
    {
        
    std::ifstream inputFile("homework_06/data/targets.txt");
    
    if(inputFile.fail())
    {
        std::cout << "Error: Could not open the targets file" << std::endl;
        return;
    }
    
    for(int j = 0; j < 5; j++)
    {
    for(int i = 0; i < 60; i++)
    {
        inputFile >> targetXInTime[j][i];
    }
    }
    
    for(int j = 0; j < 5; j++)
    {
    for(int i = 0; i < 60; i++)
    {
        inputFile >> targetYInTime[j][i];
    }
    }
    
    inputFile.close();
    }

    void OutputFile(int StepCount, float HistoryX[], float HistoryY[], float HistoryDir[], int HistoryState[], int HistoryTarget[]) 
    {
    std::ofstream OutFile("output.txt");

    if (OutFile.fail()) {
        std::cout << "Error: Could not create output file!" << std::endl;
        return;
    }

    // Header for the file
    OutFile << "Step,TargetID,X,Y,Direction,State" << std::endl;

    for (int i = 0; i < StepCount; i++) {
        OutFile << i << "," 
                << HistoryTarget[i] << "," 
                << HistoryX[i] << "," 
                << HistoryY[i] << "," 
                << HistoryDir[i] << "," 
                << HistoryState[i] << std::endl;
    }

    OutFile.close();
    std::cout << "Data successfully saved to output.txt" << std::endl;
}