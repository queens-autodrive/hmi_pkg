# cpp_ros2_pkg <- Repository name here
A template repository for ROS2 C++ packages. <- description here<br />
<img src="./system_architecture.svg" width="600">

# Table of Contents
1. [Workspaces](#Workspaces)
2. [Dependencies](#Dependencies)
3. [ROS2 Interactions](#ROS2-Interactions)
  1. [Interfaces](#Interfaces)
  2. [Launch Files](#Launch-Files)

# Template Usage
How to use the template and get setup. Follow this every time you use the template. If you are unsure about anything, reference other packages or message Justin Frank on teams.

## Creating a Repository
1. Select the template. There are 2 ways to do this.<br/>
  a. Go to https://github.com/queens-autodrive/cpp_ros2_pkg and click "Use this template" in the top right. Then click "Create a new repository".<br/>
  b. Begin creating a new repository and select queens-autodrive/cpp_ros2_pkg under "Repository template".
2. Next select a name ending in "\_pkg", "\_msgs", "\_interfaces", "\_launch". The name must be all lowercase, words seperated using underscores, and it must describe the purpose of the workspace.
3. Write a brief description on the purpose of the package.
4. Click "Create Repository".

## Cloning the Repository

### Using Vscode
TODO

### Using Command Line
1. Navigate to the github repository and click the green "Code" button. Select SSH and copy the URL.<br />
Note this only works if SSH keys are setup, you'll see an orange banner telling you they are not setup. If you need help, google around or message Justin Frank on Teams.
2. Open a terminal and navigate to the directory where you want the repo to go.
3. Run `git clone <URL>`. Paste in the URL. It should look something like `git clone git@github.com:queens-autodrive/cpp_ros2_pkg.git`.

## Modify Files
Here are all the files to modify to change the name of the ROS2 package, node, etc...
Whenever you see `my_awesome_pkg` or `my_awesome`, substitute with your repository name with and without the suffix respectively.

### src/cpp_ros2.cpp
1. Rename the src/cpp_ros2.cpp file `cpp_ros2.cpp` -> `my_awesome.cpp`.
2. In line 7, replace the include statement to include messages you need for your package. Feel free to leave it for now.
3. In line 12, replace `CppROS2` with the pascal case of your suffix free repository name `class CppROS2: public rclcpp::Node` -> `class MyAwesome: public rclcpp::Node`. Make the replacement in lines 15, 21, 23, and 48.
4. In line 16, replace `cpp_ros2` with your suffix free repository name `: Node("cpp_ros2")` -> `: Node("my_awesome")`.
5. You can also change the subscribers and publishers now if you feel like it but I'd do that afterwards.

### CMakeLists.txt
1. In line 2, replace `cpp_ros2_pkg` with your repository name `project(cpp_ros2_pkg)` -> `project(my_awesome_pkg)`
2. In line 11, replace `find_package(std_msgs REQUIRED)` with find_packages statements for all your dependencies you added earlier. Feel free to leave it for now.
3. In line 13, replace `cpp_ros2` with your suffix free repository name `add_executable(cpp_ros2 src/cpp_ros2.cpp)` -> `add_executable(my_awesome src/my_awesome.cpp)`.
4. In line 14, replace `cpp_ros2` with your suffix free repository name `ament_target_dependencies(cpp_ros2 rclcpp std_msgs)` -> `ament_target_dependencies(my_awesome rclcpp std_msgs)`.
5. In line 14, replace `std_msgs` with your dependencies if you changed them.
6. In line 17, replace `cpp_ros2` with your suffix free repository name `cpp_ros2` -> `my_awesome`.

### package.xml
1. In line 4, replace `cpp_ros2_pkg` with your repository name `<name>cpp_ros2_pkg</name>` -> `<name>my_awesome_pkg</name>`.
2. You can update 5,6,7,8 if you feel like it. Leaving it won't affect anything as we aren't publishing our packages.
3. In line 16, replace `<depend>std_msgs</depend>` with depend statements for all your dependencies you added earlier. Feel free to leave it for now.

## You're Almost Done!
You must document your package. This must be updated anytime the package is changed. This documentation is done in this file `README.md`.
1. Edit the README.md file (that's this one) by clicking the pencil icon in the top right. Update the heading and description at the top. The heading should match the repo name and the description should describe what the package does and why it exists.
2. If the package is in any workspaces, add the workspaces to the [Workspaces Section](#Workspaces).
3. Fill out [Dependencies Section](#Dependencies). Anything that you needed to install to run your package must be added.
4. List all interfaces provided by the package in the [Interfaces Section](#Interfaces) including a link to the .msg/.srv/.action file and a description of what the interface does and what it's used for.
5. List all launchfiles provided by the package in the [Launch Files Section](#Launch-Files) with a description of what each one does.
6. Now you're going to fill out the ROS2 interactions section **for each node**. If your node don't have that type of interaction, delete the arrow placeholder (if applicable) but keep the heading there in case one is added in the future.
7. For each interaction you're going to add, list **all** nodes which correspond (if this node publishes, find the node which subscribes, etc...). List the package github link, then all corresponding nodes by name provided by that package. 
8. List all publishers in the [Publishers Section](#Publishers) including the message type and description of what the publisher does.
9. List all subscribers in the [Subscriptions Section](#Subscriptions) including the message type and description of what the subscriber does.
10. List all service clients in the [Service Clients Section](#Service-Clients) including the service type and description of what the client does.
11. List all service servers in the [Service Servers Section](#Service-Servers) including the service type and description of what the server does.
12. List all action clients in the [Action Clients Section](#Action-Clients) including the service type and description of what the client does.
13. List all action servers in the [Action Servers Section](#Action-Servers) including the service type and description of what the server does.
14. List all TF2 transform broadcasters in the [Transform Broadcasters Section](#Transform-Broadcasters) including the source and destination frame and description of what the transform does and how it's obtained.
15. List all TF2 transform listeners in the [Transform Listeners Section](#Transform-Listeners) including the source and destination frame and description of what the transform does and how it's used.
16. That's it. Make sure to update the documentation whenever anything changes.
17. All you need to do now is delete this heading from the README :) To be clear, thats everything from `# Template Usage` up until (but not including) `# Workspaces`.

# Workspaces
All ROS2 workspaces which use this package.
## ros2_ws <- Workspace repository name here
Workspace link: https://github.com/queens-autodrive/ros2_ws <- Link to workspace<br />
<- Workspace description here including the purpose the package plays in the workspace

# Dependencies
Any dependencies which are required to run the package must be documented here.<br/>
`sudo apt install ...` <- Add apt dependencies here<br />
`pip3 install ...` <- Add python dependencies here<br />
`...` <- Any other steps, notes, or dependencies required to run the package here.

# ROS2 Interactions
All ROS2 interactions.

## Interfaces

### cpp_ros2_pkg/msgs/MyMessage <- message/service/action types here
<- Link to the .msg/.srv/.action file (e.g. https://github.com/queens-autodrive/autonomy_msgs/blob/main/msg/TurnSignals.msg)<br/>
<- Explaination of what the message is used for 

## Launch Files

### my_launchfile.launch <- Launchfile name here
Launches ... <- Description of what it does here

## Node: cpp_ros2 <- Node name here
### Publishers

#### std_msgs/msg/String on /topic <- Message type and topic name here
Sends a hello world message combined with an incrementing counter.
- https://github.com/queens-autodrive/cpp_ros2_pkg: cpp_ros2, imaginary_node <- List of nodes which subscribe to /topic. Each package gets its own line.
- https://github.com/queens-autodrive/python_ros2_pkg: python_ros2

### Subscriptions

#### std_msgs/msg/String on /topic <- Message type and topic name here
Recieves messages and logs the strings as INFO severity.
- https://github.com/queens-autodrive/cpp_ros2_pkg: cpp_ros2, imaginary_node <- List of nodes which publish to /topic. Each package gets its own line.
- https://github.com/queens-autodrive/python_ros2_pkg: python_ros2

### Service Clients

<- Add service clients if applicable (Keep the Service Clients heading even if there are none)

### Service Servers

<- You get the picture

### Action Clients

### Action Servers

### Transform Broadcasters

#### source_frame to destination_frame
<- explaination of what transform is, and how it's obtained/what it's used for
- https://github.com...

### Transform Listeners
