# <center>2026赛季算法组培训文档——git培训篇</center>
<p align="right">分享人：李贤喆</p>
<p align="right">2025.9.27</p>

## 课程准备

**目录**  
- [一：git基础知识与准备](#一git基础知识讲解)   
&emsp;&emsp;[1.1 什么是git](#11-什么是git)     
&emsp;&emsp;[1.2 git安装](#12-git安装)   
- [二：git基础操作](#二git基础操作)  
&emsp;&emsp;[2.1 git配置](#21git配置)   
&emsp;&emsp;[2.2 创建本地仓库](#22创建本地仓库)   
- [三：总结](#三总结) 
- [四：作业](#作业)
### 一：**git基础知识讲解**

#### 1.1 什么是git
**Git 是一种分布式版本控制系统**，代码的本地克隆就是一个完整的版本控制存储库。通过这些功能齐全的本地存储库，无论脱机还是远程都能轻松工作。开发人员会在本地提交其工作，然后再将存储库的副本与服务器上的副本进行同步。我们可以将它们存储的信息看作是一组基本文件和每个文件随时间逐步累积的差异（它们通常称作基于差异（delta-based）的版本控制）。  
下图展示了其基本原理
![示意图](./snapshots.png)
在Git中，每当你提交更新或保存项目状态时，它基本上就会对当时的全部文件创建一个快照并保存这个快照的索引。为了效率，如果文件没有修改，Git不再重新存储该文件，而是只保留一个链接指向之前存储的文件。Git 对待数据更像是一个快照流。

#### 1.2 git安装
```bash
# 安装git安装
sudo apt upgrade
sudo apt install git

# 查看下载是否正确
git --version
```
### 二：git基础操作
#### 2.1git配置
**本地账号配置**
```bash
# 用户名配置
git config --global user.name "lxz686"
# 邮箱配置
git config --global user.email "15052800918@163.com"
# --global参数会配置当前用户本地所有仓库
git config --global --list
```

配置完成后，会在/home或/下生成一个.gitconfig,包含了用户账户密码信息,记得在查看时，将右上角的显示隐藏文件打开。
```bash
# 全局免密配置
git config --global credential.helper store
```

#### 2.2创建本地仓库
**创建本地分支时，先cd进入你要推送内容所在的文件夹，再进行下面的操作**
**1.本地手动创建**
```bash
# 创建一个用于存放内容的文件夹
mkdir package_name
cd package_name
# 查看当前本地git状态
git status  
# 创建仓库，即创建.git文件夹，之后才能在该文件下使用git命令进行操作、
git init  
# 添加远程仓库(name一般使用origin)
git remote add <name> <url>  
# 查看已添加仓库
git remote -v  
```

**2.远程克隆**
```bash
# 包括对应仓库中所有分支
git clone <url>
```

**3.创建/查看/切换分支**  
一般默认分支为master,若想看到其他分支上的内容，需手动进行切换
```bash
# 查看 本地/远程/所有 分支
git branch -l/-r/-a
# 创建分支
git branch <分支名>
# 切换至远程已有的分支
git checkout <branch>
# 创建并切换至新的分支
git checkout -b <branch>
```

**4.提交**
```bash
# 添加到暂存区
git add .
# 推送到本地仓库
# -m参数可添加附带信息
git commit -m "若添加了-m此处必填"
# 推送到远程仓库
git push 
```

**5.版本回退**
```bash
git reset --hard commit_id (版本号) 
```
**版本回退风险很大，会覆盖本地所有未commit的提交**

### 三：总结
之后大家的作业统一使用git上传至gitee中的代码仓库，大家一定要熟悉git的使用方法，我们会仔细阅读大家上传的代码作业。另外请注意，不要动别人的分支，每年都有人把别人的分支删了的闹剧！

### 四：作业
**1.注册gitee账号并加入战队培训组织，在组织traing26仓库创建各自的代码分支，分支命名为自己的名字的拼音(Chen_ChengYi)**

**2.在Ubuntu中安装libopencv，并写一个opencv的Hello,World程序。利用cmake帮助你编译包含库的代码。参考： 打开chatgpt.com 问AI ：在Ubuntu中安装libopencv，并写一个opencv的Hello,World程序。利用cmake帮助你编译包含库的代码。 然后一步一步做下去。**

CMakeLists.txt
```CMake
cmake_minimum_required(VERSION 3.10)
project(HelloWorld)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(hello_world main.cpp)
target_link_libraries(hello_world ${OpenCV_LIBS})
```

main.cpp
```C++
#include <opencv2/opencv.hpp>
#include <iostream>
int main() {
    cv::Mat image = cv::Mat::zeros(300, 600, CV_8UC3);
    cv::putText(image, "Hello, World", cv::Point(50, 150),
    cv::FONT_HERSHEY_SIMPLEX, 2, cv::Scalar(255, 255, 255), 2);
    cv::imshow("Hello, World", image);
    cv::waitKey(0);
    return 0;
}
```
指令
```bash
mkdir build
cd build
cmake ..
make
./hello_world
```

**注意：上传作业时，请上传截图！！！**