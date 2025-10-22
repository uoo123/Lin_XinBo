import os
from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    bt_xml = os.path.join(
        get_package_share_directory('navigationClient'),
        'BehaviorTrees', 'NavTree.xml')

    return LaunchDescription([
        Node(
            package='navigationClient',
            executable='Treemain',
            name='tree_main',
            output='screen',
            parameters=[{'bt_xml_file': bt_xml}]
        )
    ])