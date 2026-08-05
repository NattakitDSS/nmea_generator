#include "nmea_generator.h"

#include <boost/date_time/posix_time/posix_time.hpp>
#include <nmea/nmea.h>

namespace nmea_generator {

NmeaGenerator::NmeaGenerator(const rclcpp::NodeOptions & node_options)
: Node("nmea_generator", node_options)
{
  nav_sat_fix_sub_ = create_subscription<sensor_msgs::msg::NavSatFix>(
    "nav_sat_fix_topic", rclcpp::QoS{1},
    std::bind(&NmeaGenerator::callbackNavSatFix, this, std::placeholders::_1));
  nmea_pub_ = create_publisher<nmea_msgs::msg::Sentence>("nmea_topic", rclcpp::QoS{1});
}

// // NOT WORKING
// // see https://answers.ros.org/question/377844/converting-sensors_msgsnavsatfix-to-nmea_msgssentence-messages/
// void NmeaGenerator::callbackNavSatFix(const sensor_msgs::msg::NavSatFix::ConstSharedPtr msg)
// {
//   char buf[255];  // Buffer for GPGGA sentence

//   // Time conversion
//   // uint32_t hours = msg->time / 3600;
//   // uint32_t minutes = (msg->time - (3600 * hours)) / 60;
//   // float seconds = msg->time - (float)(3600 * hours) - (float)(60 * minutes);
//   const boost::posix_time::ptime now = boost::posix_time::second_clock::local_time();
//   uint32_t hours = now.time_of_day().hours();
//   uint32_t minutes = now.time_of_day().minutes();
//   float seconds = now.time_of_day().seconds();

//   // Latitude conversion
//   char lat_dir;
//   int8_t lat_degs = msg->latitude;
//   float lat_mins = (msg->latitude - (float)lat_degs) * 60.0;

//   if (lat_degs < 0) {
//     lat_degs *= -1;
//     lat_mins *= -1;
//     lat_dir = 'S';
//   } else {
//     lat_dir = 'N';
//   }

//   // Longitude conversion
//   char lon_dir;
//   int8_t lon_degs = msg->longitude;
//   float lon_mins = (msg->longitude - (float)lon_degs) * 60.0;

//   if (lon_degs < 0) {
//     lon_degs *= -1;
//     lon_mins *= -1;
//     lon_dir = 'W';
//   } else {
//     lon_dir = 'E';
//   }

//   // Populate a GPGGA sentence
//   uint8_t len = sprintf(
//     buf, "$GPGGA,%02d%02d%04.1f,%02d%018.15f,%c,%02d%018.15f,%c,1,%d,0.9,50.4,M,46.9,M,,", hours,
//     minutes, seconds, lat_degs, lat_mins, lat_dir, lon_degs, lon_mins, lon_dir,
//     10/*msg->status.satellites_visible*/);

//   // Calculate checksum of sentence and add it to the end of the sentence
//   uint8_t checksum = 0;
//   for (int i = 1; i < len; i++) {
//     checksum ^= buf[i];
//   }
//   sprintf(&buf[len], "*%02X", checksum);

//   // Put the sentence in a ros nmea_msgs/Sentence message and publish
//   nmea_msgs::msg::Sentence nmea_msg;
//   nmea_msg.sentence = buf;
//   nmea_pub_->publish(nmea_msg);
// }

void NmeaGenerator::callbackNavSatFix(const sensor_msgs::msg::NavSatFix::ConstSharedPtr navsatfix_msg)
{
  nmeaINFO info;
  memset(&info, 0, sizeof(nmeaINFO));

  char buf[2048];
  int gen_sz;

  const boost::posix_time::ptime now = boost::posix_time::second_clock::local_time();
  info.utc.year = now.date().year();
  info.utc.mon = now.date().month();
  info.utc.day = now.date().day_number();
  info.utc.hour = now.time_of_day().hours();
  info.utc.min = now.time_of_day().minutes();
  info.utc.sec = now.time_of_day().seconds();
  info.satinfo.inuse = 10;
  info.satinfo.inview = 10;
  info.sig = navsatfix_msg->status.status < 0 ? 0: 1; // 0: no fix; 1: fix
  info.fix = navsatfix_msg->status.status < 0 ? 1: 3; // 1: no fix; 2: 2D fix
  info.lat = navsatfix_msg->latitude;
  info.lon = navsatfix_msg->longitude;
  info.elv = navsatfix_msg->altitude;
  // DEBUGING
  // info.sig = 1; // 0: no fix; 1: fix
  // info.fix = 2; // 1: no fix; 2: 2D fix
  // info.lat = 13.753484;
  // info.lon = 100.536758;
  // info.elv = 315.0;
  info.speed = 0.0;
 

  // nmea_generate() adds '\r\n' between each sequence
  gen_sz = nmea_generate(&buf[0], 2048, &info, GPGGA | GPGSA | GPRMC);
  (void)gen_sz;
  std::string setences(buf);
  std::string delimiter("\r\n");
  size_t pos = 0;
  while((pos = setences.find(delimiter)) != std::string::npos)
  {
    nmea_msgs::msg::Sentence nmea_msg;
    std::string nmea = setences.substr(0, pos);
    setences.erase(0, pos + delimiter.length());
    nmea_msg.sentence = std::string(nmea);
    nmea_pub_->publish(nmea_msg);
  }
}  

} // namespace nmea_generator

#include <rclcpp_components/register_node_macro.hpp>
RCLCPP_COMPONENTS_REGISTER_NODE(nmea_generator::NmeaGenerator)
