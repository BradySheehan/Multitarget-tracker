#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "cv_bridge/cv_bridge.h"
#include "opencv2/opencv.hpp"

#include "BaseDetector.h"
#include "Ctracker.h"
#include "TrackerSettings.h"
#include "MotionDetector.h"
#include "object_types.h"

#include "mtt_ros2_msgs/msg/tracked_object_array.hpp"

class MttRos2Node : public rclcpp::Node
{
public:
  MttRos2Node()
  : Node("mtt_ros2_node")
  {
    subscription_ = this->create_subscription<sensor_msgs::msg::Image>(
      "image_raw", 10, std::bind(&MttRos2Node::image_callback, this, std::placeholders::_1));
    publisher_ = this->create_publisher<sensor_msgs::msg::Image>("image_annotated", 10);
    tracks_publisher_ = this->create_publisher<mtt_ros2_msgs::msg::TrackedObjectArray>("tracked_objects", 10);
  }

private:
  void image_callback(const sensor_msgs::msg::Image::SharedPtr msg)
  {
    // Convert ROS image to OpenCV image
    cv_bridge::CvImagePtr cv_ptr;
    try
    {
      cv_ptr = cv_bridge::toCvCopy(msg, sensor_msgs::image_encodings::BGR8);
    }
    catch (cv_bridge::Exception& e)
    {
      RCLCPP_ERROR(this->get_logger(), "cv_bridge exception: %s", e.what());
      return;
    }

    if (!is_initialized_)
    {
      // Initialize detector and tracker
      detector_ = std::make_unique<tracking::MotionDetector>(tracking::MotionDetector::MotionType::Motion_MOG2, cv_ptr->image.cols, cv_ptr->image.rows, 30);
      TrackerSettings settings;
      tracker_ = BaseTracker::CreateTracker(settings);
      is_initialized_ = true;
    }

    // Perform detection
    std::vector<regions_t> regions(1);
    std::vector<cv::UMat> frames;
    if (detector_->CanGrayProcessing())
    {
        cv::Mat gray;
        cv::cvtColor(cv_ptr->image, gray, cv::COLOR_BGR2GRAY);
        frames.push_back(gray.getUMat(cv::ACCESS_READ));
    }
    else
    {
        frames.push_back(cv_ptr->image.getUMat(cv::ACCESS_READ));
    }
    detector_->Detect(frames, regions);

    // Perform tracking
    if (tracker_->CanColorFrameToTrack())
        tracker_->Update(regions[0], cv_ptr->image.getUMat(cv::ACCESS_READ), 30.0f);
    else
    {
        cv::Mat gray;
        cv::cvtColor(cv_ptr->image, gray, cv::COLOR_BGR2GRAY);
        tracker_->Update(regions[0], gray.getUMat(cv::ACCESS_READ), 30.0f);
    }

    // Get tracks
    std::vector<TrackingObject> tracks;
    tracker_->GetTracks(tracks);

    // Draw tracks
    for (const auto& track : tracks)
    {
        cv::Point2f rectPoints[4];
        track.m_rrect.points(rectPoints);
        for (int i = 0; i < 4; ++i)
        {
            cv::line(cv_ptr->image, rectPoints[i], rectPoints[(i+1) % 4], cv::Scalar(0, 255, 0), 2);
        }
    }

    // Publish annotated image
    publisher_->publish(*cv_ptr->toImageMsg());

    // Publish tracked objects
    mtt_ros2_msgs::msg::TrackedObjectArray tracked_objects_msg;
    tracked_objects_msg.header = msg->header;
    for (const auto& track : tracks)
    {
        mtt_ros2_msgs::msg::TrackedObject object;
        object.id = track.m_ID.ID2Module(1000); // Using a large number to avoid collisions
        object.type = TypeConverter::Type2Str(track.m_type);
        object.confidence = track.m_confidence;
        object.center.x = track.m_rrect.center.x;
        object.center.y = track.m_rrect.center.y;
        object.center.z = 0;
        object.size.x = track.m_rrect.size.width;
        object.size.y = track.m_rrect.size.height;
        object.size.z = 0;
        object.angle = track.m_rrect.angle;
        tracked_objects_msg.objects.push_back(object);
    }
    tracks_publisher_->publish(tracked_objects_msg);
  }

  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr subscription_;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_;
  rclcpp::Publisher<mtt_ros2_msgs::msg::TrackedObjectArray>::SharedPtr tracks_publisher_;
  std::unique_ptr<BaseDetector> detector_;
  std::unique_ptr<BaseTracker> tracker_;
  bool is_initialized_ = false;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MttRos2Node>());
  rclcpp::shutdown();
  return 0;
}
