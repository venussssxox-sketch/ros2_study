cmake_minimum_required(VERSION 3.8)
project(my_pkg)

# 1. 设置编译选项
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 2. 寻找依赖库
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)

# 3. 生成可执行文件
add_executable(my_node src/my_node.cpp)

# 4. 链接 ROS 2 的库
ament_target_dependencies(my_node rclcpp)

# 5. 安装规则（这是让 ros2 run 能找到命令的关键）
install(TARGETS my_node
  DESTINATION lib/${PROJECT_NAME})

# 6. 测试相关（可选，保持默认即可）
if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

# 7. 导出包信息（必须放在最后）
ament_package()