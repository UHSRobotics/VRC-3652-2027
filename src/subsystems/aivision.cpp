#include "robot/aivision.hpp"
#include "globals.hpp"

void AiVision::initialize_vision() {
    ai_vision::aivision.reset();
    ai_vision::aivision.enable_detection_types(pros::AivisionModeType::tags);
    ai_vision::aivision.set_tag_family(pros::AivisionTagFamily::tag_16H5);
}

void AiVision::april_tags_identification() {
    auto objects = ai_vision::aivision.get_all_objects();
    for (auto& object : objects) {
        if (pros::AIVision::is_type(object, pros::AivisionDetectType::tag)) {
            printf("tag\n");
            printf("id %d\n", object.id);
            printf("%d %d %d %d %d %d %d %d\n",object.object.tag.x0, object.object.tag.y0, object.object.tag.x1, object.object.tag.y1,object.object.tag.x2, object.object.tag.y2, object.object.tag.x3, object.object.tag.y3);
        }
    }
}