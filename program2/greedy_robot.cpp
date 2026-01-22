#include <iostream>
#include "robot.h"

using namespace std;

int main(int argc, char* argv[]) {
  if (argc != 6) {
    std::cout << "Please input 5 numbers only" << std::endl;
    return 0;
  }

  // Parse command line arguments
  int max_distance = atoi(argv[1]);
  int robot_x = atoi(argv[2]);
  int robot_y = atoi(argv[3]);
  int treasure_x = atoi(argv[4]);
  int treasure_y = atoi(argv[5]);

  // Create robot and treasure point locations
  Point robot_point(robot_x, robot_y);
  Point treasure_point(treasure_x, treasure_y);

  // Check if already at treasure
  if (robot_point == treasure_point) {
    std::cout << "Already there" << std::endl;
    return 0;
  }

  // Check for invalid max_distance
  if (max_distance < 0) {
    std::cout << "Distance needs to be greater than 0 or not possible" << std::endl;
    return 0;
  }

  // Check if max_distance is 0 but not at treasure
  if (max_distance == 0) {
    std::cout << "Not possible" << std::endl;
    return 0;
  }

  // Find all shortest paths
  Robot robot(robot_point, treasure_point, max_distance);
  robot.FindAllShortestPaths();

  // Get and print all paths
  const std::vector<std::string>& all_paths = robot.GetPaths();
  for (const std::string& path : all_paths) {
    std::cout << path << std::endl;
  }

  // Print number of paths
  std::cout << "Number of paths: " << robot.GetNumberOfPaths() << std::endl;

  return 0;
}
