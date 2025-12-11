#include "construction.hh"

MyDetectorConstruction::MyDetectorConstruction()
{}

MyDetectorConstruction::~MyDetectorConstruction()
{}

G4VPhysicalVolume* MyDetectorConstruction::Construct()
{
    //Materials

    G4NistManager *nist = G4NistManager::Instance();

    G4Material *worldMat = nist->FindOrBuildMaterial("G4_AIR");
    G4Material *AlMat = nist->FindOrBuildMaterial("G4_Al");
    G4Material *CuMat = nist->FindOrBuildMaterial("G4_Cu");  //pereti din Cu ai tubului de RX
    G4Material *PbMat = nist->FindOrBuildMaterial("G4_Pb");
    G4Material *BeMat = nist->FindOrBuildMaterial("G4_Be");
    G4Material *WMat = nist->FindOrBuildMaterial("G4_W");
    G4Material *SiMat = nist->FindOrBuildMaterial("G4_Si");
    G4Material *GeMat = nist->FindOrBuildMaterial("G4_Ge");
    
    G4Material *voidMat = new G4Material("void", 1, 1.008*g/mole, 1e-25*g/cm3, kStateGas, 2.73*kelvin, 3e-18*pascal);

//==================================================================================

    //Volumes - tub de raze X

    G4Box *solidWorld = new G4Box("solidWorld", .35*m, .35*m, .35*m);  //world volume
    G4LogicalVolume *logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicWorld");
    G4VPhysicalVolume *physWorld = new G4PVPlacement(0, G4ThreeVector(0, 0, 0), logicWorld, "physWorld", 0, false, 0);

    G4Tubs *solidTube1 = new G4Tubs("solidTube1", 3.55*cm, 5*cm, 10.45*cm, 0*deg, 360*deg);  //cell 2 jos (pereti tub)
    G4LogicalVolume *logicTube1 = new G4LogicalVolume(solidTube1, CuMat, "logicTube1");
    G4VPhysicalVolume *physTube1 = new G4PVPlacement(0, G4ThreeVector(0, 0, 10.45*cm), logicTube1, "physTube1", logicWorld, false, 0);

    G4Tubs *solidTube2 = new G4Tubs("solidTube2", 0*cm, 3.55*cm, 10.45*cm, 0*deg, 360*deg);  //cell 1 jos (vid tub)
    G4LogicalVolume *logicTube2 = new G4LogicalVolume(solidTube2, voidMat, "logicTube2");
    G4VPhysicalVolume *physTube2 = new G4PVPlacement(0, G4ThreeVector(0, 0, 10.45*cm), logicTube2, "physTube2", logicWorld, false, 0);

    G4Tubs *solidTube3 = new G4Tubs("solidTube3", 0*cm, 3.55*cm, 3.5*cm, 0*deg, 360*deg);  //cell 1 sus (vid tub)
    G4Box *solidBox1 = new G4Box("solidBox1", .5*cm, 3.521*cm, 3.5*cm);  //cell 2 sus
    G4RotationMatrix *rotBox1 = new G4RotationMatrix();

    G4SubtractionSolid *solidSubtraction1 = new G4SubtractionSolid("solidSubtraction1", solidTube3, solidBox1, rotBox1, G4ThreeVector(3.05*cm, 0, 0));  //solidTube3 - solidBox1
    G4LogicalVolume *logicSubtraction1 = new G4LogicalVolume(solidSubtraction1, voidMat, "logicSubtraction1");
    G4VPhysicalVolume *physSubtraction1 = new G4PVPlacement(0, G4ThreeVector(0, 0, 24.4*cm), logicSubtraction1, "physSubtraction1", logicWorld, false, 0);

    G4Box *solidBox2 = new G4Box("solidBox2", .04*cm, 2*cm, 1.75*cm);  //cell 3 filtru 0.8 mm Be
    G4LogicalVolume *logicBox2 = new G4LogicalVolume(solidBox2, BeMat, "logicBox2");
    G4VPhysicalVolume *physBox2 = new G4PVPlacement(0, G4ThreeVector(2.51*cm, 0, -1.25*cm), logicBox2, "physBox2", logicSubtraction1, false, 0);

    G4Tubs *solidTube4 = new G4Tubs("solidTube4", 0*cm, .96*cm, 1.5*cm, 0*deg, 360*deg);  //cell 4 anod din W
    G4LogicalVolume *logicTube4 = new G4LogicalVolume(solidTube4, WMat, "logicTube4");
    G4RotationMatrix *rotTube4 = new G4RotationMatrix();
    rotTube4->rotateY(-20*deg);
    G4VPhysicalVolume *physTube4 = new G4PVPlacement(rotTube4, G4ThreeVector(-.513*cm, 0, .25*cm), logicTube4, "physTube4", logicSubtraction1, false, 0);

    G4Tubs *solidTube5 = new G4Tubs("solidTube5", 0*cm, 1.55*cm, .5*cm, 0*deg, 360*deg);  //cell 98 gaura
    G4RotationMatrix *rotTube5 = new G4RotationMatrix();
    rotTube5->rotateY(90*deg);

    G4SubtractionSolid *solidSubtractionHole = new G4SubtractionSolid("solidSubtractionHole", solidBox1, solidTube5, rotTube5, G4ThreeVector(0, 0, -1.25*cm));  //cell 2 drept de sus, cu gaura cell 98
    G4LogicalVolume *logicSubtractionHole = new G4LogicalVolume(solidSubtractionHole, CuMat, "logicSubtractionHole");
    G4VPhysicalVolume *physSubtractionHole = new G4PVPlacement(0, G4ThreeVector(3.05*cm, 0, 24.4*cm), logicSubtractionHole, "physSubtractionHole", logicWorld, false, 0);

    G4Tubs *solidTube6 = new G4Tubs("solidTube6", 3.55*cm, 5*cm, 3.5*cm, 0*deg, 360*deg);  //cell 2 sus
    G4Box *solidBox3 = new G4Box("solidBox3", 1.225*cm, 3.521*cm, 3.5*cm);
    G4RotationMatrix *rotBox3 = new G4RotationMatrix();

    G4SubtractionSolid *solidSubtraction2 = new G4SubtractionSolid("solidSubtraction2", solidTube6, solidBox3, rotBox3, G4ThreeVector(3.775*cm, 0, 0));  //solidTube6 - solidBox3
    G4LogicalVolume *logicSubtraction2 = new G4LogicalVolume(solidSubtraction2, CuMat, "logicSubtraction2");
    G4RotationMatrix *rotSubtraction2 = new G4RotationMatrix();
    G4VPhysicalVolume *physSubtraction2 = new G4PVPlacement(rotSubtraction2, G4ThreeVector(0, 0, 24.4*cm), logicSubtraction2, "physSubtraction2", logicWorld, false, 0);


    //Volumes - colimator din plumb

    G4Tubs *solidCollimator = new G4Tubs("solidCollimator", 3.12*cm, 10*cm, .75*cm, 0*deg, 360*deg);  //cell 13 colimator
    G4LogicalVolume *logicCollimator = new G4LogicalVolume(solidCollimator, PbMat, "logicCollimator");
    G4RotationMatrix *rotCollimator = new G4RotationMatrix();
    rotCollimator->rotateY(90*deg);
    G4VPhysicalVolume *physCollimator = new G4PVPlacement(rotCollimator, G4ThreeVector(30*cm, 0, 23.15*cm), logicCollimator, "physCollimator", logicWorld, false, 0);  // pozitia pt. simularile din 2025 (radiobiologie)


    // Volumes - filtru de 4 mm Al (adaugat in decembrie 2025)

    G4Tubs *solidFilter = new G4Tubs("solidFilter", 0*cm, 3.5*cm, 0.2*cm, 0*deg, 360*deg);
    G4LogicalVolume *logicFilter = new G4LogicalVolume(solidFilter, AlMat, "logicFilter");
    G4RotationMatrix *rotFilter = new G4RotationMatrix();
    rotFilter->rotateY(90*deg);
    G4VPhysicalVolume *physFilter = new G4PVPlacement(rotFilter, G4ThreeVector(28*cm, 0, 23.15*cm), logicFilter, "physFilter", logicWorld, false, 0);


    //Volumes - spectrometrul

    G4Box *solidUnion = new G4Box("solidUnion", 0.05*mm, 5*cm, 5*cm);
    logicUnion = new G4LogicalVolume(solidUnion, voidMat, "logicUnion");
    G4VPhysicalVolume *physUnion = new G4PVPlacement(0, G4ThreeVector(5.5*cm, 0, 23.15*cm), logicUnion, "physUnion", logicWorld, false, 0);


//==================================================================================

    //Visualization

    G4VisAttributes *blue = new G4VisAttributes(G4Colour::Blue());
    G4VisAttributes *blue2 = new G4VisAttributes(G4Colour::Blue());
    G4VisAttributes *yellow = new G4VisAttributes(G4Colour::Yellow());
    G4VisAttributes *green = new G4VisAttributes(G4Colour::Green());
    G4VisAttributes *brown = new G4VisAttributes(G4Colour::Brown());
    G4VisAttributes *red = new G4VisAttributes(G4Colour::Red());

    blue->SetVisibility(true);
    blue2->SetVisibility(true);
    blue2->SetForceSolid(true);
    green->SetVisibility(true);
    brown->SetVisibility(true);

    logicTube1->SetVisAttributes(blue);
    logicTube2->SetVisAttributes(yellow);
    logicSubtraction1->SetVisAttributes(yellow);
    logicSubtractionHole->SetVisAttributes(blue);
    logicBox2->SetVisAttributes(green);
    logicTube4->SetVisAttributes(brown);
    logicSubtraction2->SetVisAttributes(blue);
    logicCollimator->SetVisAttributes(brown);
    logicFilter->SetVisAttributes(red);
    logicUnion->SetVisAttributes(blue2);

    
    return physWorld;
}

void MyDetectorConstruction::ConstructSDandField()
{
    MySensitiveDetector *sensDet = new MySensitiveDetector("SensitiveDetector");
    G4SDManager::GetSDMpointer()->AddNewDetector(sensDet);
    logicUnion->SetSensitiveDetector(sensDet);
}
