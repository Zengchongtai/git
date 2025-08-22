#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIMES 100 
#define MAX_HISTORY 100
#define VERSION "1.1 beta 25818b"

//version 1.1 beta 25818b
/*
    update log:
    .1 添加了版本号
    .2 更新 游戏统计
    .3 更新 随机数位数选择
    .4 更新 最大猜测次数
    .5 更新 偏好设置
    .6 优化 随机数生成算法
    .7 优化 游戏体验及界面
    .8 优化 代码与注释

    problems:
    .1 多次使用goto语句
    .2 非文本输入验证在多地出现 有代码重复的情况
*/

void output_statistics(int guess_time);//输出游戏统计
void output_key(int random_number_array[]);//输出正确答案
void generate_random_number(int random_number_array[]);//生成不重复随机数
void judge(int random_number_array[],int input_number_array[],int *numofA,int *numofB);//判断用户输入
int exam_repeat_num(int input_number_array[]);//判断用户输入是否重复
void clean_screen(void);//清屏

//声明 默认参数变量
int digits_of_random_number=4;//随机数生成默认4位数
int max_guess_times=32;//最大猜测次数默认32次

//声明 其他变量
int input_number,numofA,numofB,guess_time;

//声明 标志变量 想改goto,但是没有goto太麻烦了 而且说实话很多标志变量几乎没用
int startgame=1;
int menu=1;
int in_settings=1;
int show_key=1;

//声明 历史记录结构体 结构数组变量
struct history{
    int guess_number;
    int guess_times;
    int guess_result_A;
    int guess_result_B;
};
struct history history_array[100]={{0,0,0,0}};

//主函数
int main()
{   
    //初始化随机数生成器种子
    srand(time(NULL));

    //游戏开始 循环
    while(startgame)
    {
        restart:;

        //重新初始化标志变量
        in_settings=1,menu=1,show_key=1;

        //声明两个列表
        int random_number_array[6]={0};//生成的随机数数组
        int input_number_array[6]={0};//输入的数字数组
        
        //生成一个四位的随机数
        generate_random_number(random_number_array);//结果保存在生成的随机数数组中
    
        //循环
        guess_time=0;//初始化猜的次数
        while(menu)//主界面
        {   
            printf("\n============ 猜数字游戏 %s ============\n\n",VERSION);
            printf("当前随机数位数:%d\n",digits_of_random_number);
            printf("当前最大猜测次数:%d\n",max_guess_times);
            printf("\n[1] 重新生成随机数\n[2] 显示答案\n[3] 游戏统计\n[4] 偏好设置\n[5] 退出游戏\n");
            printf("\n请输入数字:");

            //接收用户输入并进行输入验证
            if (scanf("%d",&input_number)!= 1) {
                clean_screen();
                printf("输入错误 请输入一个数字\n");
                while(getchar() != '\n');  // 清理输入缓冲区
                continue;
            }
            while(getchar() != '\n');  // 清理输入缓冲区中的换行符
            
            if (input_number == 1)//重新生成随机数
            {   
                clean_screen();
                printf("已重新生成随机数\n");
                break;
            }
            else if (input_number == 2)//显示答案
            {   
                while(show_key) 
                {
                    clean_screen();
                    printf("您的游戏统计:\n");
                    output_statistics(guess_time);
                    printf("\n答案是");
                    output_key(random_number_array);
                    printf("\n\n[1] 重新生成随机数\n[2] 退出游戏");
                    printf("\n\n请输入数字以选择:");
                    int temp;
                    scanf("%d",&temp);
                    while(getchar() != '\n');  // 清理输入缓冲区
                    
                    switch(temp)
                    {
                        case 1:
                            clean_screen();
                            printf("已重新生成随机数\n");
                            goto restart;
                        case 2:
                            clean_screen();
                            printf("已退出游戏\n");
                            return 0;
                        default:
                            continue;  
                    }
            }
                

            }
            else if (input_number == 3)//游戏统计
            { 
                clean_screen();
                printf("[ 游戏统计 ]\n\n");
                output_statistics(guess_time);
                printf("\n按任意键返回...");
                while(getchar() != '\n');  // 清空输入缓冲区
                clean_screen();
                continue;
            }
            else if (input_number == 4)//偏好设置
            {
                while(in_settings)
                {   settings:;
                    clean_screen();
                    printf("[ 偏好设置 ]");
                    printf("\n\n[1] 版本信息\n[2] 游戏规则\n[3] 更改随机数位数\n[4] 更改最大猜测次数\n[5] 返回游戏");
                    printf("\n\n请输入数字以选择:");
                    int temp;

                    //输入验证
                    if (scanf("%d",&temp) != 1) 
                    {
                        clean_screen();
                        printf("输入错误 请输入一个数字\n");
                        while(getchar() != '\n');
                        goto settings;
                    }
                    while(getchar() != '\n');

                    clean_screen();
                    switch(temp)
                    {
                        case 1://版本信息
                            printf("[ 版本信息 ]\n\n当前版本: %s",VERSION);
                            break;
                        case 2://游戏规则
                            printf("[ 游戏规则 ]\n\nA表示数字和位数都正确,B表示数字正确,位置错误\n四位数中没有重复的数字");
                            break;
                        case 3://更改随机数位数
                            {   if(guess_time!=0)
                                {   clean_screen();
                                    printf("[ 更改随机数位数 ]\n\n正在游戏中,不可更改随机数位数\n在主菜单重新生成随机数后即可更改\n\n按任意键以返回偏好设置...");
                                    while(getchar() != '\n');  // 清空输入缓冲区
                                    //getchar();
                                    goto settings;//回到偏好设置主界面
                                }
                                change_digits_random_numbers:;
                                int temp=digits_of_random_number;//防止digits_of_random_number变量被肆意改变
                                printf("[ 更改随机数位数 ]\n\n位数仅限4-6位,当前位数:%d\n\n",digits_of_random_number);
                                printf("请输入生成的随机数的位数:");
                                
                                //输入验证
                                if (scanf("%d",&temp) != 1) 
                                {
                                    clean_screen();
                                    printf("输入错误 请输入一个数字\n");
                                    while(getchar() != '\n');
                                    goto change_digits_random_numbers;
                                }
                                while(getchar() != '\n');

                                if (temp>=4 && temp<=6)
                                {   
                                    clean_screen();
                                    printf("[ 更改随机数位数 ]\n\n设置成功\n当前随机数位数已更改为:%d位数",temp);
                                    digits_of_random_number=temp;
                                    break;
                                }
                                else
                                {   
                                    clean_screen();
                                    printf("不符合要求,请重新设置随机数位数\n\n");
                                    goto change_digits_random_numbers;
                                }
                            }
                        case 4://更改最大猜测次数
                            {   change_max_guess_times:;
                                int temp=max_guess_times;//防止max_guess_times变量被肆意改变
                                printf("[ 更改最大猜测次数 ]\n\n范围是5-%d次,当前最大猜测次数:%d\n\n",MAX_TIMES,max_guess_times);
                                printf("请输入新的最大猜测次数：");

                                //输入验证
                                if (scanf("%d",&temp) != 1) 
                                {
                                    clean_screen();
                                    printf("输入错误 请输入一个数字\n");
                                    while(getchar() != '\n');
                                    goto change_max_guess_times;
                                }
                                while(getchar() != '\n');

                                if(temp >= 5 && temp <= MAX_TIMES)
                                {   
                                    clean_screen();
                                    max_guess_times=temp;
                                    printf("[ 更改最大猜测次数 ]\n\n设置成功\n当前最大猜测次数为%d", temp);
                                }
                                else
                                {   
                                    clean_screen();
                                    printf("不符合要求,请重新设置最大猜测次数\n\n");
                                    goto change_max_guess_times;
                                }
                                break;
                            }
                        case 5:
                        {
                            in_settings=0;
                            break;
                        }
                        default:goto settings;//非法处理 回到偏好设置主界面
                    }
                    
                    if(in_settings)//只有在没有手动退出时才显示返回提示
                    {
                        //返回处理
                        printf("\n\n按任意键返回...");
                        while(getchar() != '\n');  // 清空输入缓冲区
                        //getchar(); 
                    }
                    

                }
                
            }
            else if (input_number == 5)//退出游戏
            {   
                clean_screen();
                printf("已退出游戏\n");
                return 0;
            }
            else//判断输入
            {   int min,max;

                //判断用户输入范围
                switch(digits_of_random_number)
                {
                    case 4:min=1000;max=9999;break;
                    case 5:min=10000;max=99999;break;
                    case 6:min=100000;max=999999;break;
                }
                if (input_number <min|| input_number >max)
                {
                    clean_screen();
                    printf("请输入%d位不重复数字(%d-%d)\n",digits_of_random_number,min,max);
                    continue;
                }
                
                //将用户输入加载入输入数组
                int i_n_temp=input_number;
                for(int i=digits_of_random_number-1;i>=0;i--)
                {
                    input_number_array[i] = i_n_temp % 10;
                    i_n_temp/=10;
                }
                if(exam_repeat_num(input_number_array)==0){clean_screen();printf("不能有重复的数字\n");continue;}
                judge(random_number_array,input_number_array,&numofA,&numofB);//判断
                guess_time++;

                //判断次数是否用尽
                if (guess_time>=max_guess_times)
                {   
                    clean_screen();
                    printf("[ 次数用尽 ]\n\n");
                    output_statistics(guess_time-1);
                    printf("游戏结束，你已用%d次机会\n\n按任意键重新开始游戏\n",guess_time-1);
                    while(getchar() != '\n'); 
                    clean_screen();
                    break;
                }

                //输出结果
                clean_screen();
                //output_key(random_number_array);输出正确结果 调试
                printf("\n[已猜次数] %d [最大次数] %d\n",guess_time,max_guess_times);
                if(numofA!=digits_of_random_number)
                    {
                        printf("[您的输入]%d\n[结果] A:%d B:%d\n",input_number,numofA,numofB);
                        history_array[guess_time-1].guess_number=input_number;
                        history_array[guess_time-1].guess_result_A=numofA;
                        history_array[guess_time-1].guess_result_B=numofB;
                        history_array[guess_time-1].guess_times=guess_time;
                    }
                if(numofA==digits_of_random_number)//判断完全正确
                    {
                        printf("恭喜你，猜对了！\n该数字为");
                        output_key(random_number_array);
                        printf("\n\n按任意键重新开始游戏...");
                        getchar();
                        clean_screen();
                        menu=0;
                        break;
                    }
            }
        }
    }
    return 0;
}

//输出游戏统计
void output_statistics(int guess_time)
{
    for(int i=0;i<guess_time;i++)
    {   //[1] 您猜的是:1145 A:1 B:2
        printf("[%d] ",history_array[i].guess_times);//游戏次数
        printf("您猜的是:%d ",history_array[i].guess_number);//用户输入
        printf("A:%d ",history_array[i].guess_result_A);//A
        printf("B:%d\n",history_array[i].guess_result_B);//B
    }
}

//输出答案
void output_key(int random_number_array[])
{
    for(int i=0;i<digits_of_random_number;i++)
    {
        printf("%d",random_number_array[i]);
    }

}

//清理屏幕输出 判断系统环境
void clean_screen(void)
{
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif
}

//判断用户输入的数字是否没有重复数字
int exam_repeat_num(int input_number_array[])
{
    int used_numbers[10]={0};
    for(int i=0;i<digits_of_random_number;i++)
    {
        used_numbers[input_number_array[i]]++;
    }
    for(int l=0;l<10;l++)
    {
        if(used_numbers[l]>1){return 0;}//有重复数字
    }
    return 1;//无重复数字
}

//生成没有重复数字的随机数
void generate_random_number(int random_number_array[])
{   
    //将历史记录清空
    for(int v=0;v<guess_time;v++)
    {
        history_array[v].guess_number=0;
        history_array[v].guess_result_A=0;
        history_array[v].guess_result_B=0;
        history_array[v].guess_times=0;
    }
    int used_numbers[10]={0};
    int num;
    //单独生成第一个数 确保不为0
    random_number_array[0]=rand()%9+1;
    used_numbers[random_number_array[0]]=1;
    //生成剩下的数 确保不重复
    for(int y=1;y<digits_of_random_number;y++)
    {
        do
        {
            num=rand()% 10;
        } while(used_numbers[num]);
        random_number_array[y]=num;
        used_numbers[random_number_array[y]]=1;
    }
    
    //洗牌算法
    /*
    int digits[10]={0,1,2,3,4,5,6,7,8,9};
    //洗牌
    for(int i=9;i>0;i--)
    {
        int j=rand()%(i+1);
        int temp=digits[i];
        digits[i]=digits[j];
        digits[j]=temp;
    }
    //检查第一位是否为0并调整
    if(digits[0]==0)
    {
        for(int i=1;i<10;i++)
        {
            if(digits[i]!=0)
            {
                int temp=digits[i];
                digits[i]=digits[0];
                digits[0]=temp;
                break;
            }
        }
    }*/

}

//判断用户输入
void judge(int random_number_array[],int input_number_array[],int *numofA,int *numofB)
{   
    *numofA=0;*numofB=0;//初始化计数器
    for(int j=0;j<digits_of_random_number;j++)
    {   
        if(random_number_array[j] == input_number_array[j])
        {
            (*numofA)++;
        }
        else
        {
            for(int i=0;i<digits_of_random_number;i++)
            {
                if(random_number_array[j]==input_number_array[i])
                {
                    (*numofB)++;
                    break;
                }
            }
        }
    }
}