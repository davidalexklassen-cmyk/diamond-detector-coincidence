#ifndef CONFIG_HH
#define CONFIG_HH
#include "G4SystemOfUnits.hh"
#include "globals.hh"
#include <chrono>
#include <atomic>

namespace cfg
{
    // Detector Layer dimension
    inline bool pcb_3x3 = false; //false = 5x5 pcb
    inline G4double pcb_width = 30. *mm;
    inline G4double pcb_length =  30. *mm;
    inline G4double pcb_thickness =  1.8 *mm;

    // Detector config
    inline G4double detector_resolution_FWHM = 96 * keV;
    inline G4double detector_rot_world = 0. *deg; // - is rotating detectors left, + right, around the foil
    inline G4double rot_L = -45 *deg;
    inline G4double rot_R = 45 *deg;   
    inline G4double radius_L = 26.5 *cm;
    inline G4double radius_R = 22.5 *cm;
    inline G4double active_diamond_detector_width = 4.3*mm;
    inline G4double active_diamond_detector_length = 4.3*mm;
    inline G4double active_diamond_detector_thickness = 500 *um;
    inline G4double detector_height_offset = 5.2 *mm;

    inline G4int layer_n_stacked = 1;
    inline G4double layer_spacing = 1.*cm;


    // Target and holder
    inline G4double foilThickness = 0.01 * cm;
    inline G4double depth_target = 400 *um;
    inline G4double length_target = 12.5 *mm;
    inline G4double width_target = 27 *mm;
    inline G4double foil_width = 12.2 *mm;
    inline G4double foil_length = 9.1 *mm;

    // Beam spread. 1 equals 1mm Gaussian spread
    inline G4double beamEnergy = 6. * MeV;
    inline G4double scalar_y = 0.2;
    inline G4double scalar_x = 1;

    //-----------------------------------------------------------------------------------
    // no touchy
    inline std::atomic<G4long>eventsStarted{};
    inline std::chrono::steady_clock::time_point tStart;
    inline G4bool bias_active = false;
    inline G4long nEvents = 0;
    inline G4String filename = "output.root";
    inline G4String foilMat = "G4_POLYETHYLENE";

    inline G4double ArmAngle(int k) {return (k== 0 ? rot_L:rot_R) + detector_rot_world;}
    inline G4double ArmRadius(int k) {return (k== 0 ? radius_L:radius_R);}

    inline G4double biasDTheta(int k) {return std::atan(0.5 * pcb_width / ArmRadius(k));}
    inline G4double biasDPhi(int k)
    {
        const G4double rho = ArmRadius(k) * std::sin(std::abs(ArmAngle(k)));
        return std::atan((0.5 * pcb_length + std::abs(cfg::detector_height_offset)) / rho);
    }

}
#endif