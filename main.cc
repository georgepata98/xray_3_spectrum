#include <iostream>
#include <ctime>
#include <climits>

#include "G4AnalysisManager.hh"
#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4VisManager.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"
#include "G4ScoringManager.hh"

#include "Randomize.hh"

#include "construction.hh"
#include "physics.hh"
#include "action.hh"

int main(int argc, char** argv)
{
  unsigned long long int totalEvents = 2000000000;
  G4bool viz = false;  // de setat pe false in simulari
  G4int visEvents = 30;  // nr. de evenimente care sa fie afisate in GUI

  G4int eventsPerRun = 2000000000;
  G4int nOfRuns = totalEvents / eventsPerRun;
  G4int eventsInFinalRun = totalEvents - eventsPerRun * nOfRuns;


  // UI Manager

  G4UImanager *UImanager = G4UImanager::GetUIpointer();
  G4ScoringManager::GetScoringManager();

  // UI Executive

  G4UIExecutive *ui = nullptr;
  if(argc == 1) { ui = new G4UIExecutive(argc, argv); }

  // Run Manager

  G4RunManager *runManager = new G4RunManager();
  runManager->SetUserInitialization(new MyDetectorConstruction());
  runManager->SetUserInitialization(new MyPhysicsList());
  runManager->SetUserInitialization(new MyActionInitialization());
  runManager->Initialize();

  // Vis Manager

  G4VisManager *visManager = new G4VisExecutive();
  visManager->Initialize();


  if(ui)
  {
    if(viz)
    {
      UImanager->ApplyCommand("/vis/open TSG");
      UImanager->ApplyCommand("/vis/viewer/set/viewpointVector 1 1 1");
      UImanager->ApplyCommand("/vis/drawVolume");
      UImanager->ApplyCommand("/vis/viewer/set/style wireframe");
      UImanager->ApplyCommand("/vis/viewer/set/auxiliaryEdge true");
      UImanager->ApplyCommand("/vis/viewer/set/autoRefresh true");
      UImanager->ApplyCommand("/vis/scene/add/axes");
      UImanager->ApplyCommand("/vis/scene/add/volume");
      UImanager->ApplyCommand("/vis/scene/add/trajectories smooth");
      UImanager->ApplyCommand("/vis/scene/endOfEventAction accumulate"); // accumulates all events seen in one Run

      runManager->BeamOn(visEvents);
      ui->SessionStart();  // activate GUI
    }

    delete ui;
  }
  else
  {
    G4String command = "/control/execute ";
    G4String fileName = argv[1];
    UImanager->ApplyCommand(command + fileName);
  }
  

  if(!viz)
  {
    for(G4int i = 0; i < nOfRuns; ++i)
    {
      G4Random::setTheSeed(time(0) + i);
      runManager->BeamOn(eventsPerRun);

      std::this_thread::sleep_for(std::chrono::milliseconds(1500));
    }
    if(eventsInFinalRun > 0)
    {
      G4Random::setTheSeed(time(0) + nOfRuns);
      runManager->BeamOn(eventsInFinalRun);
    }
  }


  delete visManager;
  delete runManager;

  return 0;
}

