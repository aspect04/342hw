#include "robot.h"

#include <string>
#include <algorithm>
#include <vector>

Robot::Robot(Point robot_point, Point treasure_point, int max_distance): current_(robot_point), treasure_(treasure_point) {
  this->max_distance_ = max_distance;
}

void Robot::CountPaths(Point pos, Point target, std::string current_path,
                       char last_dir, int consecutive_count,
                       int remaining_distance) {
  // Base case: reached treasure
  if (pos == target) {
    if (remaining_distance == 0) {
      // Check if path already exists before adding
      if (std::find(paths_.begin(), paths_.end(), current_path) == paths_.end()) {
        paths_.push_back(current_path);
      }
    }
    return;
  }

  // stop if cant reach treasure
  int distance_to_target = pos.FindingShortestDistance(target);
  if (remaining_distance < distance_to_target) {
    return;
  }

  // try all four directions
  std::vector<std::pair<char, Point>> moves = {
      {'N', Point(pos.x_, pos.y_ + 1)},
      {'S', Point(pos.x_, pos.y_ - 1)},
      {'E', Point(pos.x_ + 1, pos.y_)},
      {'W', Point(pos.x_ - 1, pos.y_)}
  };

  for (auto& move : moves) {
    char direction = move.first;
    Point new_pos = move.second;
    int new_consecutive_count =
        (direction == last_dir) ? consecutive_count + 1 : 1;

    // Check if we exceed max consecutive moves in same direction
    if (new_consecutive_count > max_distance_) {
      continue;
    }

    // Move closer to treasure (no backtracking)
    int current_dist_to_target = pos.FindingShortestDistance(target);
    int new_dist_to_target = new_pos.FindingShortestDistance(target);

    if (new_dist_to_target < current_dist_to_target) {
      CountPaths(new_pos, target, current_path + direction, direction,
                 new_consecutive_count, remaining_distance - 1);
    }
  }
}

void Robot::FindAllShortestPaths() {
  // Calculate shortest possible distance: |xr - xt| + |yr - yt|
  shortest_distance_ = current_.FindingShortestDistance(treasure_);

  // Start recursive pathfinding
  CountPaths(current_, treasure_, "", ' ', 0, shortest_distance_);
}

const std::vector<std::string>& Robot::GetPaths() const {
  return paths_;
}

int Robot::GetShortestDistance() const {
  return shortest_distance_;
}

int Robot::GetNumberOfPaths() const {
  return paths_.size();
}
