#ifndef _M_ROOM_H__
#define _M_ROOM_H__

#include "util.hpp"
#include "logger.hpp"
#include "online.hpp"
#include "db.hpp"
#include <vector>

#define BOARD_ROW 15
#define BOARD_COL 15
#define CHESS_WHITE 1
#define CHESS_BLACK 2

typedef enum{ GAME_START, GAME_OVER}room_statu;

class room
{
    private:
        uint64_t _room_id;// 房间唯一标识符
        room_statu _statu;// 房间状态
        int _player_count; // 玩家数量，决定了什么时候销毁房间
        uint64_t _white_id;// 白棋玩家ID
        uint64_t _black_id;// 黑棋玩家ID
        user_table* _tb_user;// 用户信息表的句柄，输赢结算
        online_manager* _online_user;// 线上用户管理句柄,获取id对应的连接
        std::vector<std::vector<int>> _board;// 棋盘

    private:
        bool five(int row,int col,int row_off,int col_off,int color)
        {

        }

        // 判断下了该位置的棋子后是否出现胜利情况
        uint64_t check_win(int row,int col,int color)
        {

        }

    public:
        room(uint64_t room_id,user_table* tb_user,online_manager* online_user):
            _room_id(room_id),_statu(GAME_START),_player_count(0),
            _tb_user(tb_user),_online_user(online_user),
            _board(BOARD_ROW,std::vector<int>(BOARD_COL,0))
        {
            DLOG("%lu room create success!",_room_id);
        }

        ~room()
        {
            DLOG("%lu room is destroyed!",_room_id);
        }

        uint64_t id(){ return _room_id; }
        room_statu statu(){ return _statu; }
        int player_count(){ return _player_count; }
        void add_white_user(uint64_t uid){ _white_id = uid;_player_count++; }
        void add_black_user(uint64_t uid){ _black_id = uid;_player_count++; }
        uint64_t get_white_user(){ return _white_id; }
        uint64_t get_black_user(){ return _black_id; }

        // 处理下棋动作
        Json::Value handle_chess(Json::Value& req)
        {
            Json::Value json_resp = req;
            int chess_row = req["row"].asInt();
            int chess_col = req["col"].asInt();
            uint64_t cur_uid = req["uid"].asUInt64();
            // 1.判断房间中的两个玩家是否都在线，任意一方不在线，判断另一方胜利
            if(_online_user->is_in_game_room(_white_id) == false)
            {
                json_resp["result"] = true;
                json_resp["reason"] = "The other party disconnects, you win!";
                json_resp["winner"] = (Json::UInt64)_black_id;
                return json_resp;
            }
            if(_online_user->is_in_game_room(_black_id) == false)
            {
                json_resp["result"] = true;
                json_resp["reason"] = "The other party disconnects, you win!";
                json_resp["winner"] = (Json::UInt64)_white_id;
                return json_resp;
            }

            // 2.获取走棋位置是否合理（是否已经被占用）

            // 3.判断是否有玩家胜利（从当前走的位置判定是否存在五星连珠）
        }

        // 处理聊天动作
        void handle_chat(Json::Value& req);

        // 处理玩家退出动作
        void handle_exit(u_int64_t uid);

        // 总的请求处理函数，在函数内部，区分请求类型，根据不同的请求调用不同的处理函数，得到响应进行广播
        void handle_request(Json::Value &req)
        {
            Json::Value json_resp;
            // 1.当前请求的房间号是否和当前房间匹配
            uint64_t room_id = req["room_id"].asUInt64();
            if(room_id != _room_id)
            {
                json_resp["optype"] = req["optype"].asString();
                json_resp["result"] = false;
                json_resp["reason"] = "room_id not match!";
                broadcast(json_resp);
                return;
            }


        }

        // 将制定的信息广播给房间中的所有玩家
        void broadcast(Json::Value& rsp);

};


#endif