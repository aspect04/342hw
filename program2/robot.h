#ifndef ROBOT_H
#define ROBOT_H

#include <string>
#include <algorithm>
#include <vector>

struct Point {
  int x_ = 0;
  int y_ = 0;

  Point(int x, int y) {
    x_ = x;
    y_ = y;
  }

  bool operator==(const Point& other) const {
    return x_ == other.x_ && y_ == other.y_;
  }

  int FindingShortestDistance(const Point& other) const {
    return abs(x_ - other.x_) + abs(y_ - other.y_);
  }
};

// Robot class to handle pathfinding
class Robot {
  public:
    Robot(Point robot_point, Point treasure_point, int max_distance);

    // Main function to find all shortest paths
    void FindAllShortestPaths();

    // Get all paths
    const std::vector<std::string>& GetPaths() const;

    // Get shortest distance
    int GetShortestDistance() const;

    // Get number of paths
    int GetNumberOfPaths() const;
  private:
    Point current_;
    Point treasure_;
    int max_distance_;
    int shortest_distance_;
    std::vector<std::string> paths_;

    // Helper function to find all shortest paths recursively
    void CountPaths(Point pos, Point target, std::string current_path,
                  char last_dir, int consecutive_count, int remaining_distance);


};

#endif  // ROBOT_H
