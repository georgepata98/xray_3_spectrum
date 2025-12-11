#include "run.hh"

MyRunAction::MyRunAction()
: G4UserRunAction()
{
    G4RunManager::GetRunManager()->SetPrintProgress(0);
    
    // Creare histograma si ntuple pentru spectrul razelor X

    auto analysisManager = G4AnalysisManager::Instance();
    analysisManager->SetNtupleMerging(true);

    analysisManager->CreateH1("Egamma", "Photon energy spectrum", 150, 0, 150);  //nbins, x_min, x_max
    analysisManager->CreateNtuple("Xray", "Photon energies");
    analysisManager->CreateNtupleDColumn("Energy");
    analysisManager->FinishNtuple();
}

MyRunAction::~MyRunAction()
{}

void MyRunAction::BeginOfRunAction(const G4Run* run)
{
    G4int runID = run->GetRunID();
    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->Reset();
    G4RunManager::GetRunManager()->SetRandomNumberStore(false);

    auto analysisManager = G4AnalysisManager::Instance();

    G4String fileName = ("spectrum_Run" + std::to_string(runID) + ".root").c_str();
    analysisManager->OpenFile(fileName);  //deschiderea fisierului .root la inceput de Run
}

void MyRunAction::EndOfRunAction(const G4Run* run)
{
    G4int runID = run->GetRunID();  //ID-ul Run-ului curent

    G4int nOfEvents = run->GetNumberOfEvent();
    if(nOfEvents == 0) return;

    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->Merge();

    // Umplerea fisierului .root la final de Run

    auto analysisManager = G4AnalysisManager::Instance();

    analysisManager->Write();
    analysisManager->CloseFile();
}
