#ifndef __LEO_SYSTEM_HPP__
#define __LEO_SYSTEM_HPP__

// This is a coupled model, meaning it has no internal computation, and is
// used to connect atomic models.  So, it is necessary to include coupled.hpp
#include <modeling/devs/coupled.hpp>

#ifdef EMBED
    #include "../../IO_Models/accelerometerInput.hpp"
    #include "../../IO_Models/digitalInput.hpp"
    #include "../../IO_Models/digitalOutput.hpp"
    #include "../../IO_Models/joystickInput.hpp"
    #include "../../IO_Models/lcdOutput.hpp"
    #include "../../IO_Models/lightSensorInput.hpp"
    #include "../../IO_Models/microphoneInput.hpp"
    #include "../../IO_Models/pwmOutput.hpp"
    #include "../../IO_Models/temperatureSensorInput.hpp"
#else
    #include <lib/iestream.hpp>
#endif

// We include any models that are directly contained within this coupled model
#include <sat.hpp>
#include <odu.hpp>

namespace cadmium::blinkySystem {
    class leoSystem : public Coupled {
        public:
        leoSystem(const std::string& id): Coupled(id){

            // Declare and initialize all controller models (non-input/output)
            auto sat = addComponent<Sat>("sat");
            auto odu = addComponent<Odu>("odu");

            // Connect any non-input/output models with coupling
            addCoupling(sat->beam_out,odu->beam_in);

        #ifdef EMBED

            // Declare and initialize all embedded input/output models
            auto greenLed = addComponent<DigitalOutput>("greenLed",GPIO_PORT_P2,GPIO_PIN1);
            auto redLed = addComponent<DigitalOutput>("redLed",GPIO_PORT_P1,GPIO_PIN0);

            // Connect IO models with coupling to the system
            addCoupling(sat->beam_out,greenLed->in);
            addCoupling(odu->signal_out,redLed->in);

        #else

            // Declare and initialize all simulated input files (these must exist in the file system before compilation)
            // (NOT APPLICABLE FOR THIS MODEL: the ODU gets its input from the satellite)

            // Connect the input files to the rest of the simulation with coupling
            // (NOT APPLICABLE FOR THIS MODEL)

        #endif
        }
    };
} // namespace cadmium::blinkySystem

#endif // __LEO_SYSTEM_HPP__
