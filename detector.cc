#include "detector.hh"

MySensitiveDetector::MySensitiveDetector(G4String name)
: G4VSensitiveDetector(name)
{}

MySensitiveDetector::~MySensitiveDetector()
{}

G4bool MySensitiveDetector::ProcessHits(G4Step *aStep, G4TouchableHistory *ROhist)
{
  // Check if this is the first step in the volume (only when the photon enters the volume, not every step)

  if(aStep->IsFirstStepInVolume())
  {
    auto particle = aStep->GetTrack()->GetDefinition();

    if(particle == G4Gamma::GammaDefinition())  // se pot compara si 2 stringuri, daca aveam particleName si gasit fotonii ca "gamma"
    {
      G4double KE = aStep->GetTrack()->GetKineticEnergy();

      auto analysisManager = G4AnalysisManager::Instance();  // de aici este accesat G4AnalysisManager share-uit in intreaga aplicatie (vezi si run.cc), deci nu trebuie sa pass-uim pointeri intre clase
      analysisManager->FillH1(0, KE / keV);
      analysisManager->FillNtupleDColumn(0, 0, KE / keV);
      analysisManager->AddNtupleRow(0);
    }
  }

  return true;
}