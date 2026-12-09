#pragma once

class AiVision {
    public:
        //don't need a constructor; please tell if I should incldue it
        void scoring_drive(int forward);
        void release_alignment();
    private:
        bool configured = false;
        bool stopped_at_goal = false;
        static constexpr double scoring_width = 0.0; //we need to set this to the distance in which our bot scores with perfect accuracy
        bool read_tag(double& center_x, double& width);
        void stop_drive();
};