#ifndef __ODU_HPP__
#define __ODU_HPP__

// This is an atomic model, meaning it has its' own internal logic/computation
// So, it is necessary to include atomic.hpp
#include <modeling/devs/atomic.hpp>
#include <limits>

#if !defined NO_LOGGING || !defined EMBED
    #include <iostream>
#endif

namespace cadmium::blinkySystem {
    // The four states of the ODU (LEO document, Figure 3)
    enum OduPhase { PASSIVE, ACQUIRE_LOCK, TX_RX, RELEASE_LOCK };

    // A class to represent the state of this specific model
    // All atomic models will have their own state
    struct OduState {

        // sigma is a mandatory variable, used to advance the time of the simulation
        double sigma;

        // Declare model-specific variables
        OduPhase phase;

        // Set the default values for the state constructor for this specific model
        // passive waits for an input, so sigma is infinity
        OduState(): sigma(std::numeric_limits<double>::infinity()), phase(PASSIVE)  {}
    };

#if !defined NO_LOGGING || !defined EMBED 
    /**
     * This function is used to output the current state of the model to the .csv output
     * file after each internal transition.  This is used to verify the accuracy of the
     * simulation.
     *
     * @param out output stream.
     * @param s state to be represented in the output stream.
     * @return output stream with sigma and phase already inserted.
     */
    std::ostream& operator<<(std::ostream &out, const OduState& state) {
        const char* names[] = {"passive", "acquire_lock", "tx_rx", "release_lock"};
        out << "{phase: " << names[state.phase] << ", sigma: " << state.sigma << "}";
        return out;
    }
#endif

    // Atomic model of the Outdoor Unit (LEO document, Figure 3)
    class Odu : public Atomic<OduState> {
     private:

     public:

        // Declare ports for the model

        // Input ports
        Port<bool> beam_in;

        // Output ports
        Port<bool> signal_out;

        // Declare variables for the model's behaviour
        double acquireLockTime;
        double releaseLockTime;
        bool activeLow;     // true when beam_in is a button (pressed = 0 = ON)

        /**
         * Constructor function for this atomic model, and its respective state object.
         *
         * @param id ID of the new Odu model object, will be used to identify results on the output file
         * @param buttonInput true if beam_in comes from a button (active low)
         */
        Odu(const std::string& id, bool buttonInput = false): Atomic<OduState>(id, OduState()) {

            // Initialize ports for the model

            // Input Ports
            beam_in  = addInPort<bool>("beam_in");

            // Output Ports
            signal_out = addOutPort<bool>("signal_out");

            // Initialize variables for the model's behaviour
            acquireLockTime = 1.0;
            releaseLockTime = 0.5;
            activeLow = buttonInput;
        }

        /**
         * The transition function is invoked each time the value of
         * state.sigma reaches 0.
         *
         * In this model, acquire_lock goes to tx_rx and release_lock goes to passive.
         * Both wait for an input, so sigma is infinity.
         *
         * @param state reference to the current state of the model.
         */
        void internalTransition(OduState& state) const override {

            if(state.phase == ACQUIRE_LOCK)
                state.phase = TX_RX;
            else
                state.phase = PASSIVE;

            state.sigma = std::numeric_limits<double>::infinity();

        }

        /**
         * The external transition function is invoked each time external data
         * is sent to an input port for this model.
         *
         * In this model, beam_in ON in passive goes to acquire_lock, and beam_in OFF
         * in tx_rx goes to release_lock. Any other input is ignored and the time left
         * in the current state is kept.
         *
         * @param state reference to the current model state.
         * @param e time elapsed since the last state transition function was triggered.
         */
        void externalTransition(OduState& state, double e) const override {

            // Keep the time left in the current state (for ignored inputs)
            state.sigma -= e;

            // First check if there are un-handled inputs for the "beam_in" port
            if(!beam_in->empty()){

                // The variable x is created to handle the external input values in sequence.
                // The getBag() function is used to get the next input value.
                for( const auto x : beam_in->getBag()){
                    bool on = (x != activeLow);
                    if (state.phase == PASSIVE && on) {
                        state.phase = ACQUIRE_LOCK;
                        state.sigma = acquireLockTime;
                    } else if (state.phase == TX_RX && !on) {
                        state.phase = RELEASE_LOCK;
                        state.sigma = releaseLockTime;
                    }
                }
            }

        }

        /**
         * This function outputs any desired state values to their associated ports.
         *
         * In this model, signal_out is ON (true) when leaving acquire_lock and OFF (false)
         * when leaving release_lock.
         *
         * @param state reference to the current model state.
         */
        void output(const OduState& state) const override {

            signal_out->addMessage(state.phase == ACQUIRE_LOCK);

        }

        /**
         * It returns the value of state.sigma for this model.
         *
         * This function is the same for all models, and does not need to be changed.
         *
         * @param state reference to the current model state.
         * @return the sigma value.
         */
        [[nodiscard]] double timeAdvance(const OduState& state) const override {

            return state.sigma;

        }
    };
} // namespace cadmium::blinkySystem

#endif // __ODU_HPP__
