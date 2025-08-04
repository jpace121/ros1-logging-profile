/* Copyright 2025 James Pace
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * This Source Code Form is "Incompatible With Secondary Licenses", as
 * defined by the Mozilla Public License, v. 2.0.
 */

#include <chrono>
#include <memory>
#include <cstdlib>

#include "ros/ros.h"

using namespace std::chrono_literals;

class Publisher
{
  public:
    Publisher():
        nh_{}
    {
        timer_ = nh_.createTimer(ros::Duration(0.1), [this](const ros::TimerEvent&)
        {
            double val = 0;
            const auto start = std::chrono::steady_clock::now();
            for(int i = 0; i < 10000; i++)
            {
                val = val + 0.001*(1.0 - val);
                ROS_INFO_STREAM("Val is " << val);
            }
            const auto end = std::chrono::steady_clock::now();

            const std::chrono::duration<double> diff = end - start;
            ROS_INFO_STREAM("Time delta: " << diff.count());

            std::exit(0);
        }, true);
    }

  private:
    ros::NodeHandle nh_;
    ros::Timer timer_;
};

int main(int argc, char * argv[])
{
    ros::init(argc, argv, "publisher");
    auto node = Publisher();
    ros::spin();
    return 0;
}
