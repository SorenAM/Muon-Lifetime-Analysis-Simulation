#include "DetectorConstruction.hh"

#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4PVPlacement.hh"
#include "G4ThreeVector.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4RotationMatrix.hh"

G4VPhysicalVolume* DetectorConstruction::Construct()
{
  auto* nist  = G4NistManager::Instance();
  // NIST doesn't have WOOD so create our own for funsies
  // Wood is mostly cellulose-like compounds (Mostly Carbon and Hydroxides)
  auto* C = nist->FindOrBuildElement("C");
  auto* H = nist->FindOrBuildElement("H");
  auto* O = nist->FindOrBuildElement("O");
  // Typical bulk wood density varies a lot; 0.6-0.9 g / cubic cm is common.
  auto* woodMat = new G4Material("Wood", 0.7 * g/cm3, 3);
  // Dry wood-ish mass fractions https://research.fs.usda.gov/treesearch/42245
  woodMat->AddElement(C, 0.50);
  woodMat->AddElement(O, 0.44);
  woodMat->AddElement(H, 0.06);
  // Construct materials from NIST
  auto* wood  = woodMat;
  auto* air   = nist->FindOrBuildMaterial("G4_AIR");
  auto* lead  = nist->FindOrBuildMaterial("G4_Pb");
  auto* scint = nist->FindOrBuildMaterial("G4_PLASTIC_SC_VINYLTOLUENE");

  // Toggle checking of volumes overlapping
  G4bool checkOverlaps = true;

  // --- Define geometry dimensions ---
  // Scintillator (Just the square part)
  G4double scintX  = 16.0 * cm;
  G4double scintY  = 1.5 * cm;
  G4double scintZ  = 16.0 * cm;
  // Lead brick (2 of them but build as one for now/change later)
  G4double brickX   = 10.5 * cm;
  G4double brickY   = 5.5 * cm;
  G4double brickZ   = 20.5 * cm;
  G4double brickGap = 1.0  * mm;
  // Wood box container
  G4double woodThickness = 1.5 * cm;
  G4double woodX = 47.0 * cm;
  G4double woodY = 27.0 * cm;
  G4double woodZ = 28.5 * cm;
  // Emptiness of Wood box
  G4double emptyX = woodX - 2.0 * woodThickness;
  G4double emptyY = woodY - 2.0 * woodThickness;
  G4double emptyZ = woodZ - 2.0 * woodThickness;
  // World size
  G4double worldXYZ = 2.0 * m;
  // ------------------------------------------------------------------
  
  // --- World ---
  auto* solidWorld = new G4Box("World", worldXYZ/2, worldXYZ/2, worldXYZ/2);
  auto* logicWorld = new G4LogicalVolume(solidWorld, // its solid
                                         air,        // its material
                                         "WorldLV"); // its name
  auto* physWorld = new G4PVPlacement(nullptr,         // no rotation
                                     G4ThreeVector(), // at (0,0,0)
                                     logicWorld,      // its logical volume
                                     "WorldPV",       // its name
                                     nullptr,         // its mother  volume
                                     false,           // no boolean operation
                                     0,               // copy number
                                     checkOverlaps);  // overlaps checking
  logicWorld->SetVisAttributes(G4VisAttributes::GetInvisible()); // Set the World Volume invisible
  // ------------------------------------------------------------------

  // --- Wood box container ---
  // Wood box container (nested volumes: wood shell + air cavity)
  auto* solidWoodOuter = new G4Box("WoodOuter", woodX/2, woodY/2, woodZ/2);
  auto* logicWoodOuter = new G4LogicalVolume(solidWoodOuter, wood, "WoodBoxLV");
  auto* woodVis        = new G4VisAttributes(G4Colour(0.55, 0.27, 0.07, 0.2));
  logicWoodOuter->SetVisAttributes(woodVis);

  new G4PVPlacement(nullptr,         // no rotation
                    G4ThreeVector(), // at (0,0,0)
                    logicWoodOuter,  // its logical volume
                    "WoodBoxPV",     // its name
                    logicWorld,      // its mother volume
                    false,           // no boolean operatio
                    0,               // copy number
                    checkOverlaps);  // overlaps check bool

  // Air cavity inside the wood box
  auto* solidWoodInner = new G4Box("WoodInner", emptyX/2, emptyY/2, emptyZ/2);
  auto* logicWoodInner = new G4LogicalVolume(solidWoodInner, air, "WoodInnerLV");
  logicWoodInner->SetVisAttributes(G4VisAttributes::GetInvisible());

  new G4PVPlacement(nullptr,         // no rotation
                    G4ThreeVector(), // at (0,0,0)
                    logicWoodInner,  // its logical volume
                    "WoodInnerPV",   // its name
                    logicWoodOuter,  // its mother volume
                    false,           // no boolean operation
                    0,               // copy number
                    checkOverlaps);  // overlaps check bool
  // ------------------------------------------------------------------

  // --- Lead brick shielding ---
  auto* solidBrick = new G4Box("Brick", brickX/2, brickY/2, brickZ/2);
  auto* logicBrick = new G4LogicalVolume(solidBrick, lead, "BrickLV");
  auto* brickVis   = new G4VisAttributes(G4Colour(0.25, 0.25, 0.25, 1.0));
  logicBrick->SetVisAttributes(brickVis);

  // Side-by-side along X and stacked on each other in Z
  G4double xOffset = (brickX/2) + (brickGap/2);
  // Y positions: bottom layer sits on wood top surface, top layer sits on bottom layer
  G4double yBottom = (woodY/2) + (brickY/2);
  G4double yTop    = yBottom + brickY + brickGap;

  // Rotate bricks by 90 deg
  G4RotationMatrix* rot = new G4RotationMatrix();
  rot->rotateY(0.0 * deg);

  new G4PVPlacement(rot,        // no rotation
                    G4ThreeVector(-xOffset, yBottom, 0), // bottom brick
                    logicBrick,     // its logical volume
                    "BrickPV",      // its name
                    logicWorld,     // its motherVolume
                    false,          // no boolean operation
                    0,              // copy number
                    checkOverlaps); // overlaps check bool
  new G4PVPlacement(rot,
                    G4ThreeVector(+xOffset, yBottom, 0), //bottom brick
                    logicBrick,
                    "BrickPV",
                    logicWorld,
                    false,
                    1,              // copy number
                    checkOverlaps);
    new G4PVPlacement(rot,
                    G4ThreeVector(-xOffset, yTop, 0), // Top brick
                    logicBrick,
                    "BrickPV",
                    logicWorld,
                    false,
                    2,              // copy number
                    checkOverlaps);
    new G4PVPlacement(rot,
                    G4ThreeVector(+xOffset, yTop, 0), // top brick
                    logicBrick,
                    "BrickPV",
                    logicWorld,
                    false,
                    3,              // copy number
                    checkOverlaps);
  // ------------------------------------------------------------------

  // --- Scintillator inside wood box ---
  auto* solidScint = new G4Box("Scint", scintX/2, scintY/2, scintZ/2);
  fScintLV = new G4LogicalVolume(solidScint, scint, "ScintLV");
  auto* scintVis = new G4VisAttributes(G4Colour(0.60, 0.80, 1.00, 0.30));
  fScintLV->SetVisAttributes(scintVis);

  new G4PVPlacement(nullptr,         // no rotation
                    G4ThreeVector(), // at (0,0,0)
                    fScintLV,        // its logical volume
                    "ScintPV",       // its name
                    logicWoodInner,  // its motherVolume
                    false,           // no boolean operation
                    0,               // copy number
                    checkOverlaps);  // overlaps check bool
  // ------------------------------------------------------------------
    
  return physWorld;
}