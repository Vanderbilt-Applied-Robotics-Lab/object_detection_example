# object_detection_example
In-class example for object detection

## Downloading Code
1. Navigate to examples workspace source folder: `cd ~/workspaces/examples_ws/src`
2. Download code: `git clone https://github.com/Vanderbilt-Applied-Robotics-Lab/object_detection_example.git`

## Compiling Code
1. Navigate to examples workspace: `cd ~/workspaces/examples_ws`
2. Compile the code: `colcon build`

## Running Code
1. Run the USB camera (remember to replace arguments with your device parameters): `ros2 run usb_cam usb_cam_node_exe --ros-args -p video_device:=/dev/video2 -p image_width:=1280 -p image_height:=720 -p framerate:=30.0 -p pixel_format:=mjpeg2rgb`
2. Navigate to the examples workspace: `cd ~/workspaces/examples_ws`
3. Source the examples workspace: `source install/setup.bash`
4. Run the code: `ros2 run blue_puck_tracker blue_puck_tracker`

