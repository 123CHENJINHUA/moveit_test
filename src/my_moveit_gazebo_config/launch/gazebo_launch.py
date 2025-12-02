import os
import launch
import launch_ros
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
import launch_ros.parameter_descriptions

def generate_launch_description():
    # 获取URDF文件路径
    package_name = 'my_moveit_gazebo_config'  # 替换为你的包名
    urdf_file_name = 'my_robot.xacro'  # 替换为你的URDF文件名

    default_urdf_file_path = os.path.join(
        get_package_share_directory(package_name),
        'config',
        urdf_file_name
    )

    default_gazebo_file_path = os.path.join(
        get_package_share_directory(package_name),
        'worlds',
        'my_env.world'
    )
   

    action_declare_arg_model_path = launch.actions.DeclareLaunchArgument(
        name='model', default_value=str(default_urdf_file_path),description='URDF file'
    )

    substitutions_command_result = launch.substitutions.Command(['xacro ', launch.substitutions.LaunchConfiguration('model')])
    robot_description_value = launch_ros.parameter_descriptions.ParameterValue(substitutions_command_result,value_type=str)
    
    # 启动机器人状态发布节点
    action_robot_state_publisher= launch_ros.actions.Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        output='screen',
        parameters=[{'robot_description': robot_description_value},{'use_sim_time': True},{"publish_frequency":15.0}]
    )


     # 启动Gazebo节点
    gazebo_launch_file = os.path.join(
        get_package_share_directory('gazebo_ros'),
        'launch',
        'gazebo.launch.py'
    )
    action_gazebo = launch.actions.IncludeLaunchDescription(
        launch.launch_description_sources.PythonLaunchDescriptionSource(gazebo_launch_file),
        launch_arguments=[('world', default_gazebo_file_path),('verbose', 'true')]
    )

    # 启动机器人模型加载到Gazebo
    action_spawn_entity = launch_ros.actions.Node(
        package='gazebo_ros',
        executable='spawn_entity.py',
        name='spawn_entity',
        arguments=['-topic', '/robot_description', '-entity', 'fairino5_v6_robot'],
        output='screen'
    )



    default_rviz_file_path = os.path.join(
        get_package_share_directory(package_name),
        'rviz',
        'robot.rviz'
    )
    
    action_joint_state_publisher = launch_ros.actions.Node(
        package='joint_state_publisher',
        executable='joint_state_publisher',
        name='joint_state_publisher',
        output='screen'
    )

    

    action_rviz = launch_ros.actions.Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        output='screen',
        arguments=['-d', default_rviz_file_path]
    )
    return LaunchDescription([
        action_declare_arg_model_path,
        action_robot_state_publisher,
        # action_joint_state_publisher,
        # action_rviz,
        action_gazebo,
        action_spawn_entity
    ])
