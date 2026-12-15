#pragma once
#include <cstdint>
class Elevator;
class Drivetrain;
class AiVision {
public:
    AiVision(Elevator& elevator, Drivetrain& drivetrain);
    void scoring_drive(double elevator_position);
    void release_alignment();
    void auto_align_control(bool a_pressed);
private:
    Elevator& m_elevator;
    Drivetrain& drive;
    static constexpr double CAMERA_CENTER_X = 160.0;
    static constexpr double TURN_KP = 0.30; //for steering toward the tag; different from angular KP. TODO: Tune it
    static constexpr double TURN_TOLERANCE = 6.0; //TODO: Set the tolerance
    static constexpr double MIN_TURN = 8.0; //TODO: TUNE
    static constexpr double MAX_TURN = 35.0; //TODO: TUNE
    static constexpr int MAX_FORWARD = 40; //TODO: Choose a controlled speed to move when close to goal
    static constexpr int TURN_DIRECTION = 1;

    //put measured stopping width here in camera pixels
    static constexpr double scoring_width = 0.0;

    // use the same units as m_elevator.get_elevator_position()
    static constexpr double ELEVATOR_SCORING_POSITION = 0.0; //Basically as high as possible (I have no idea what that is); WE NEED TO SET THIS TODO!!!
    static constexpr double ELEVATOR_TOLERANCE = 5.0; //TODO: Tune in those same position units

    //starting settings; not measured clearance distances
    //we need to tune these
    static constexpr double AUTO_START_WIDTH = scoring_width * 0.45; //minimum tag width needed to start aut movement; smaller means too far away
    static constexpr double BACKUP_CLEAR_WIDTH = scoring_width * 0.70; //when backing up, this is the threshold that stops the drivetrain from backing up (at this value or below)
    static constexpr double ELEVATOR_READY_WIDTH = scoring_width * 0.85; //pause forward movement if elevator too low. also used when deciding whether to back up at the start
    static constexpr double MIN_WIDTH = scoring_width * 1.05; //threshold to being too close to the goal
    static constexpr double MAX_DRIVE_ERROR = 25.0; //f tag is this many pixels off centre, this is the threshold that stops the drivetrain and only turns
    static constexpr int AUTO_FORWARD = 25; //ormal automatic forward power before applying the approach speed limit
    static constexpr double MIN_FORWARD = 8.0; //min approach speed limit to help overcome friction; stopping checks still override it
    static constexpr double APPROACH_KP = 160.0; //converts the remaining pixel-width fraction into a forward-power limit
    static constexpr int BACKUP_POWER = 18; //amount of power ot back up
    int selected_tag_id = -1;
    enum class Phase { waiting, backing_up, approaching, stopped };
    Phase phase = Phase::waiting;
    std::uint32_t approach_started = 0;
    void scoring_drive();
    double calculate_turn(double error);
    int calculate_forward(double error, double width);
    void back_up(double width);
    bool read_tag(double& center_x, double& width);
    void stop_drive();
    void abort_alignment();
};
