#ifndef __SAT_HPP__
#define __SAT_HPP__

// This is an atomic model, meaning it has its' own internal logic/computation
// So, it is necessary to include atomic.hpp
#include <modeling/devs/atomic.hpp>

#if !defined NO_LOGGING || !defined EMBED
    #include <iostream>
#endif

namespace cadmium::blinkySystem {
    // A class to represent the state of this specific model
    // All atomic models will have their own state
    struct SatState {

        // sigma is a mandatory variable, used to advance the time of the simulation
        double sigma;

        // Declare model-specific variables
        bool illuminate;

        // Set the default values for the state constructor for this specific model
        SatState(): sigma(0), illuminate(false)  {}
    };

#if !defined NO_LOGGING || !defined EMBED 
    /**
     * This function is used to output the current state of the model to the .csv output
     * file after each internal transition.  This is used to verify the accuracy of the
     * simulation.
     *
     * @param out output stream.
     * @param s state to be represented in the output stream.
     * @return output stream with sigma and illuminate already inserted.
     */
    std::ostream& operator<<(std::ostream &out, const SatState& state) {
        out << "{illuminate: " << state.illuminate << ", sigma: " << state.sigma << "}";
        return out;
    }
#endif

    // Atomic model of the Satellite (LEO document, Figure 2)
    class Sat : public Atomic<SatState> {
     private:

     public:

        // Declare ports for the model

        // Output ports
        Port<bool> beam_out;

        // Declare variables for the model's behaviour
        double passiveTime;
        double illuminateTime;

        /**
         * Constructor function for this atomic model, and its respective state object.
         *
         * @param id ID of the new Sat model object, will be used to identify results on the output file
         */
        Sat(const std::string& id): Atomic<SatState>(id, SatState()) {

            // Initialize ports for the model

            // Output Ports
            beam_out = addOutPort<bool>("beam_out");

            // Initialize variables for the model's behaviour
            passiveTime = 4.0;
            illuminateTime = 3.0;


            // The model starts in passive
            state.sigma = passiveTime;
        }

        /**
         * The transition function is invoked each time the value of
         * state.sigma reaches 0.
         *
         * In this model, the satellite switches between passive and illuminate.
         *
         * @param state reference to the current state of the model.
         */
        void internalTransition(SatState& state) const override {

            state.illuminate = !state.illuminate;

            if(state.illuminate)
                state.sigma = illuminateTime;
            else
                state.sigma = passiveTime;

        }

        /**
         * The satellite has no input ports, so this function is never invoked.
         *
         * @param state reference to the current model state.
         * @param e time elapsed since the last state transition function was triggered.
         */
        void externalTransition(SatState& state, double e) const override {

        }

        /**
         * This function outputs any desired state values to their associated ports.
         *
         * In this model, beam_out is ON (true) when leaving passive and OFF (false)
         * when leaving illuminate.
         *
         * @param state reference to the current model state.
         */
        void output(const SatState& state) const override {

            beam_out->addMessage(!state.illuminate);

        }

        /**
         * It returns the value of state.sigma for this model.
         *
         * This function is the same for all models, and does not need to be changed.
         *
         * @param state reference to the current model state.
         * @return the sigma value.
         */
        [[nodiscard]] double timeAdvance(const SatState& state) const override {

            return state.sigma;

        }
    };
} // namespace cadmium::blinkySystem

#endif // __SAT_HPP__
