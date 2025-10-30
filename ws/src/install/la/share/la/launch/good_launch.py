import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    pkg_solver = get_package_share_directory('la') 
    solver_params_path = os.path.join(pkg_solver, 'config', 'solver_params.yaml')
    
    pkg_launch = get_package_share_directory('la')
    video_params_path = os.path.join(pkg_launch, 'config', 'video_player_params.yaml')

    video_player_node = Node(
        package='video_player',
        executable='pub', 
        name='video_player',
        output='screen',
        parameters=[video_params_path],
    )
    armor_detector_node = Node(
        package='armor_detector',
        executable='detector', 
        name='armor_detector',
        output='screen',
    )
    solver_node = Node(
        package='armor_solver',
        executable='solver',   
        name='armor_solver',
        output='screen',
        parameters=[solver_params_path], 
    )
    plotter_node = Node(
        package='plotter',  
        executable='plotter', 
        name='plotter',
        output='screen',
    )
    odom_to_base_link_tf = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        name='odom_to_base_link_publisher',
        arguments=[
            '0', '0', '0',    # x, y, z 平移 (米)
            '0', '0', '0',    # roll, pitch, yaw 旋转 (弧度)
            'odom',           # 父坐标系 (frame_id)
            'base_link'       # 子坐标系 (child_frame_id)
        ],
        output='screen'
    )
    
    base_link_to_camera_tf = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        name='base_link_to_camera_publisher',
        arguments=[
            '0.', '0', '0.',  
            '0', '0', '0',      # 旋转
            'base_link',        # 父坐标系
            'camera_optical_frame' # 子坐标系
        ],
        output='screen'
    )
    return LaunchDescription([
        video_player_node,
        armor_detector_node,
        solver_node,
        plotter_node,
        odom_to_base_link_tf,
        base_link_to_camera_tf
    ])