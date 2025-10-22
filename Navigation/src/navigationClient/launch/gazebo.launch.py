import os
from launch import LaunchDescription
from launch.actions import ExecuteProcess, SetEnvironmentVariable
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    nav2_bringup = get_package_share_directory('nav2_bringup')

    return LaunchDescription([
        SetEnvironmentVariable('TURTLEBOT3_MODEL', 'waffle'),
        SetEnvironmentVariable(
            'GAZEBO_MODEL_PATH',
            os.path.join('/opt/ros/humble/share/turtlebot3_gazebo/models') +
            ':' + os.environ.get('GAZEBO_MODEL_PATH', '')
        ),
        # SetEnvironmentVariable('__NV_PRIME_RENDER_OFFLOAD', '1'),
        # SetEnvironmentVariable('__GLX_VENDOR_LIBRARY_NAME', 'nvidia'),
        # SetEnvironmentVariable('GAZEBO_GPU_RENDERING', '1'),

        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                os.path.join(nav2_bringup, 'launch', 'tb3_simulation_launch.py')
            ),
            launch_arguments={'headless': 'True'}.items()
        )
    ])