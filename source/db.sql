create database if not exists gobang;
use gobang;

create table if not exists user (
    id int primary key auto_increment,
    username varchar(32),
    password varchar(32),
    score int,
    total_count int,
    win_count int
);