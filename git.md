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
### 一：git基础知识讲解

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
**1.本地手动创建**
```bash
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

**3.提交**
```bash
# 添加到暂存区
git add .
# 推送到本地仓库
# -m参数可添加附带信息
git commit -m "若添加了-m此处必填"
# 推送到远程仓库
git push 
```

**4.版本回退**
```bash
git reset --hard commit_id (版本号) 
```

**5.查看并切换分支**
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

**6.分支合并**


