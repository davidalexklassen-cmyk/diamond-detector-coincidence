#include "construction.hh"

DetectorConstruction::DetectorConstruction()
{}

DetectorConstruction::~DetectorConstruction()
{}

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    double pcb_hlength = 0.5 * cfg::pcb_length;
    double pcb_hwidth = 0.5 * cfg::pcb_width;
    double pcb_hthickness = 0.5 * cfg::pcb_thickness;

    double foil_hthickness = 0.5 * cfg::foilThickness;
    double foil_hlength = 0.5 * cfg::foil_length;
    
    double hdepth_target = 0.5 * cfg::depth_target;
    double hwidth_target = 0.5 * cfg::width_target;
    double hlength_target = 0.5 * cfg::length_target;
    double hcenter_foil = 0.5 * (cfg::foil_width - cfg::foil_length);

    double hactive_diamond_detector_width = 0.5 * cfg::active_diamond_detector_width;
    double hactive_diamond_detector_length = 0.5 * cfg::active_diamond_detector_length;
    double hactive_diamond_detector_thickness = 0.5 * cfg::active_diamond_detector_thickness;


    G4NistManager* nist = G4NistManager::Instance();
    
    G4Material* worldMat = nist->FindOrBuildMaterial("G4_Galactic");
    G4Box* solidWorld = new G4Box("solidWorld", 0.5*m, 0.5*m, 0.5*m);
    G4LogicalVolume* logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicWorld");
    G4VPhysicalVolume* physWorld = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicWorld, "physWorld", 0, false, 0, true);

    G4Box* solidLayer = new G4Box("solidLayer", pcb_hwidth, pcb_hlength, pcb_hthickness);
    G4LogicalVolume* logicLayer = new G4LogicalVolume(solidLayer, worldMat, "logicLayer");

    G4Material* detectorMat = new G4Material("sc_diamond", 6., 12.01*g/mole, 3.515*g/cm3);
    G4Box* solidDetector = new G4Box("solidDetector", hactive_diamond_detector_width, hactive_diamond_detector_length,hactive_diamond_detector_thickness);
    logicDetector = new G4LogicalVolume(solidDetector, detectorMat, "logicDetector");

    G4Material* scatterMatHolder = nist->FindOrBuildMaterial("G4_Al");
    G4VSolid* solidScatter = new G4Box("solidScatter", hwidth_target, hlength_target, hdepth_target);
    G4Tubs* solidZylHole = new G4Tubs("solidZylHole", 0, foil_hlength, cfg::depth_target, 0.*deg, 360. * deg);
    G4Box* solidHoleScatter = new G4Box("solidHoleScatter", hcenter_foil, foil_hlength, cfg::depth_target);

    solidScatter = new G4SubtractionSolid("scatter_hole_1", solidScatter, solidZylHole, nullptr, G4ThreeVector(hcenter_foil, 0., 0.));
    solidScatter = new G4SubtractionSolid("scatter_hole_2", solidScatter, solidZylHole, nullptr, G4ThreeVector(-hcenter_foil, 0., 0.));
    solidScatter = new G4SubtractionSolid("scatterWithHoles", solidScatter, solidHoleScatter, nullptr, G4ThreeVector(0., 0., 0.));

    G4LogicalVolume* logicScatter = new G4LogicalVolume(solidScatter, scatterMatHolder, "logicScatterHolder");
    G4VPhysicalVolume* physScatter = new G4PVPlacement(0, G4ThreeVector(0., 0., hdepth_target), logicScatter, "Holder", logicWorld, false, 0, true);
    G4Material* scatterMat = nist->FindOrBuildMaterial(cfg::foilMat);

    G4VSolid* solidFoilBody = new G4Box("solidFoilBody", hcenter_foil, foil_hlength, foil_hthickness); 
    G4VSolid* solidFoilRight = new G4Tubs("solidFoilRight", 0, foil_hlength, foil_hthickness, 270.*deg, 180. * deg);
    G4VSolid* solidFoilLeft = new G4Tubs("solidFoilLeft", 0, foil_hlength, foil_hthickness, 90.*deg, 180. * deg);

    G4UnionSolid* pillFoilLU = new G4UnionSolid("union_1", solidFoilBody, solidFoilRight, nullptr, G4ThreeVector(hcenter_foil, 0., 0.));
    G4UnionSolid* pillFoil = new G4UnionSolid("union_2", pillFoilLU, solidFoilLeft, nullptr, G4ThreeVector(-hcenter_foil, 0., 0.));
    G4LogicalVolume* logicPillFoil = new G4LogicalVolume(pillFoil, scatterMat, "logicPillFoil");
    G4VPhysicalVolume* physFoil = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicPillFoil, "Foil", logicWorld, false, 0, true);

    G4Material* pcbMat = new G4Material("FR4", 1.85 * g / cm3, 9);
    pcbMat->AddElement(nist->FindOrBuildElement("O"), 0.33984);
    pcbMat->AddElement(nist->FindOrBuildElement("C"), 0.25465);
    pcbMat->AddElement(nist->FindOrBuildElement("Si"), 0.14009);
    pcbMat->AddElement(nist->FindOrBuildElement("Ca"), 0.08726);
    pcbMat->AddElement(nist->FindOrBuildElement("Br"), 0.07500);
    pcbMat->AddElement(nist->FindOrBuildElement("Al"), 0.04112);
    pcbMat->AddElement(nist->FindOrBuildElement("H"), 0.03170);
    pcbMat->AddElement(nist->FindOrBuildElement("B"), 0.01724);
    pcbMat->AddElement(nist->FindOrBuildElement("N"), 0.01310);


    G4Box* solidHole = new G4Box("solidHole", hactive_diamond_detector_width, hactive_diamond_detector_length, hactive_diamond_detector_thickness);
    G4VSolid* solidPCB = new G4Box("solidPCB", pcb_hwidth, pcb_hlength, pcb_hthickness);

        /*
                              01 11 21 31 41
        Detector builds up -> 00 10 20 30 40
        */

    if (cfg::pcb_3x3 == false)
    {
        double dod_distance_x = 5.7 * mm; //detector on detector distance centre to centre
        double dod_distance_y = 5.7 * mm;
        for (int ix = 0; ix <5; ix++)
        {
            for(int jx = 0; jx <5; jx++)
            {
                solidPCB = new G4SubtractionSolid("hole_gen", solidPCB, solidHole, nullptr, G4ThreeVector((jx - 2) * dod_distance_x, (ix - 2) * dod_distance_y, 0.));
            }
        }

        G4LogicalVolume* logicPCB = new G4LogicalVolume(solidPCB, pcbMat, "logicPCB");
        new G4PVPlacement(nullptr, G4ThreeVector(0.,0.,0.), logicPCB, "physPCB", logicLayer, false, 0, true);

        for (int ix = 0; ix <5; ix++)
        {
            for(int jx = 0; jx <5; jx++)
            {
                new G4PVPlacement(0, G4ThreeVector((jx - 2) * dod_distance_x, (ix - 2) * dod_distance_y, 0.), logicDetector, "solidDetector", logicLayer, false, jx * 10 + ix, true);
            }
        }
    }

    else
    {
        double dod_distance_x = 6.1 * mm; //detector on detector distance centre to centre
        double dod_distance_y = 6.1 * mm;
        for (int ix = 0; ix <3; ix++)
        {
            for(int jx = 0; jx <3; jx++)
            {
                solidPCB = new G4SubtractionSolid("hole_gen", solidPCB, solidHole, nullptr, G4ThreeVector((1 - jx) * dod_distance_x, (ix - 1) * dod_distance_y, 0.));
            }
        }

        G4LogicalVolume* logicPCB = new G4LogicalVolume(solidPCB, pcbMat, "logicPCB");
        new G4PVPlacement(nullptr, G4ThreeVector(0.,0.,0.), logicPCB, "physPCB", logicLayer, false, 0, true);

        for (int ix = 0; ix <3; ix++)
        {
            for(int jx = 0; jx <3; jx++)
            {
                new G4PVPlacement(0, G4ThreeVector((jx - 1) * dod_distance_x, (ix - 1) * dod_distance_y, 0.), logicDetector, "solidDetector", logicLayer, false, jx * 10 + ix, true);
            }
        }
    };

    for (int k = 0; k < 2; ++k)
    {
        const G4double a = cfg::ArmAngle(k);
        G4RotationMatrix* rot = new G4RotationMatrix();
        rot->rotateY(a);

        for (int layer = 0; layer < cfg::layer_n_stacked; ++layer)
        {
            const G4double r = cfg::ArmRadius(k) + layer * cfg::layer_spacing;
            new G4PVPlacement(rot, G4ThreeVector(r * std::sin(a), cfg::detector_height_offset, -r * std::cos(a)), logicLayer, "physLayer", logicWorld, false, 1 + k + 2*layer, true);
        }
    }
    return physWorld;
}

void DetectorConstruction::ConstructSDandField()
{
    SensitiveDetector* sensDet = new SensitiveDetector("SensitiveDetector");
    G4SDManager::GetSDMpointer()->AddNewDetector(sensDet);
    logicDetector->SetSensitiveDetector(sensDet);
}