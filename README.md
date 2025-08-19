# Online_gobang
项目简介
这是一个基于WebSocket++和MySQL的在线五子棋对战平台，支持用户注册登录、天梯匹配、实时对战和聊天等功能。系统采用C++后端+HTML/JS前端的架构，为玩家提供流畅的对战体验。

主要功能
用户系统
•新用户注册功能

•用户登录验证

•个人信息查看

•天梯分数记录

对战系统
•智能匹配相近水平对手

•实时五子棋对战

•胜负判定与分数计算

•对战历史记录

社交功能
•实时文字聊天

•游戏内消息通知

•对战结果分享

技术实现
后端技术
•WebSocket++实现双协议支持

•MySQL存储用户数据

•JsonCpp处理数据序列化

•C++11多线程管理

前端技术
•HTML/CSS构建页面

•JavaScript实现交互

•Canvas绘制棋盘

•WebSocket实时通信

快速开始
环境要求
•Linux系统(CentOS/Ubuntu)

•GCC 7+编译器

•MySQL 5.7+

•Boost库

安装步骤
1.安装依赖库：
sudo yum install devtoolset-7-gcc devtoolset-7-gcc-c++ gdb git cmake boost-devel jsoncpp-devel mysql-community-server mysql-community-devel

2.配置MySQL数据库：

•创建数据库和用户表

•设置utf8字符集

•配置合适的密码策略

3.编译项目：
make

4.启动服务器：

./gobang_server

使用说明
1.访问 http://localhost:8080/login.html登录

2.进入游戏大厅点击"开始匹配"

3.匹配成功后自动进入对战房间

4.在对战房间中下棋和聊天

项目结构
online_gobang/
├── bin/             # 可执行文件
├── build/           # 构建目录  
├── db/              # 数据库相关
├── include/         # 头文件
├── src/             # 源代码
├── www/             # 前端资源
│   ├── css/         # 样式文件
│   ├── js/          # JavaScript
│   └── *.html       # 页面文件
├── Makefile         # 构建配置
└── README.md        # 项目说明
