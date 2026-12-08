#include "robot/aivision.hpp"
#include "globals.hpp"
#include "mvlib/api.hpp"

AiVision::AiVision() {
    ai_vision::aivision.reset();
    ai_vision::aivision.enable_detection_types(pros::AivisionModeType::tags);
    ai_vision::aivision.set_tag_family(pros::AivisionTagFamily::tag_16H5);
    april_tags_identification();
}

void AiVision::april_tags_identification() {
    static pros::Task task([] {
        auto& logger = mvlib::Logger::getInstance();
        while (true) {
            auto objects = ai_vision::aivision.get_all_objects();
            for (auto& object : objects) {
                if (pros::AIVision::is_type(object, pros::AivisionDetectType::tag)) {
                    logger.info("tag");
                    logger.info("id %d", object.id);
                    logger.info("%d %d %d %d %d %d %d %d",object.object.tag.x0, object.object.tag.y0, object.object.tag.x1, object.object.tag.y1, object.object.tag.x2, object.object.tag.y2, object.object.tag.x3, object.object.tag.y3);
                }
            }
            pros::delay(100);
        }
    });
}