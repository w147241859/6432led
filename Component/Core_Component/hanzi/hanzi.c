#include "hanzi.h"
#include "hanzifont.h"
#include "ASCII_68_Show.h"
#include "HUB_show-color.h"

//要演示的汉字二级显存 5个汉字
u8 showChineseTwoScreen[16][10] = {0};

/*
功能:	往chinese二级显存中写5个汉字
	参数:
			5个汉字的字符编码序列号
*/
void WriteTwoChineseScreen(u8 one, u8 two, u8 three, u8 four, u8 five){
	u8 count=0;
	//写第一个字
	for(count=0; count<16; count++){
		showChineseTwoScreen[count][0] = hanzi[one][count][0];//第一个字节
		showChineseTwoScreen[count][1] = hanzi[one][count][1];//第二个字节
	}
	//写第二个字
	for(count=0; count<16; count++){
		showChineseTwoScreen[count][2] = hanzi[two][count][0];//第一个字节
		showChineseTwoScreen[count][3] = hanzi[two][count][1];//第二个字节
	}	
	//写第三个字
	for(count=0; count<16; count++){
		showChineseTwoScreen[count][4] = hanzi[three][count][0];//第一个字节
		showChineseTwoScreen[count][5] = hanzi[three][count][1];//第二个字节
	}	
	//写第四个字
	for(count=0; count<16; count++){
		showChineseTwoScreen[count][6] = hanzi[four][count][0];//第一个字节
		showChineseTwoScreen[count][7] = hanzi[four][count][1];//第二个字节
	}
	//写第五个字
	for(count=0; count<16; count++){
		showChineseTwoScreen[count][8] = hanzi[five][count][0];//第一个字节
		showChineseTwoScreen[count][9] = hanzi[five][count][1];//第二个字节
	}
}
/*
	功能:针对汉字二级缓存移位一次
*/
void MoveOneBitChineseTwoScreen(){
	u8 count=0;
	u8 line =0;
	for(line=0; line<16; line++){
		for(count=0; count<10; count++){
			showChineseTwoScreen[line][count] = showChineseTwoScreen[line][count]<<1;
			showChineseTwoScreen[line][count] |=showChineseTwoScreen[line][count+1]&0x80?0x01:0x00;
		}
	}
}

/*
功能:	把二级显存的汉字写入一级显存
参数:
			line:第几行开始显示 0~16
*/
void ChineseTwoScrenn_To_OneScreen(u8 line){
	u8 count1=0;
	u8 count=0;

	for(count1=0; count1<16; count1++){
		for(count=0; count<8; count++){
			video_memory[line+count1][count] = showChineseTwoScreen[count1][count];
		}
	}
}
/*
功能:	每调用一次移动一列滚动字幕
参数:	
		line:第几行开始显示 0~16
		Chinese: 要显示的汉字数组
		count:几个汉字
*/
void ChineseCrollShow(u8 line, u8* Chinese, u8 count){
	static u8 count_num=0;//起始的第几个汉字
	static u8 count_bit=0;//第几位

	count_bit++;
	if(count_bit == 8){
		count_bit=0;
		count_num++;
		if(count_num == count)
			count_num=0;
	}
}

//=================================
//滚动汉字初始化
void CrollChineseInit(){

	
	WriteTwoChineseScreen(0,1,2,3,4);
	ChineseTwoScrenn_To_OneScreen(16);
	
	SetCharLineColor(1, GREEN);
	SetCharLineColor(2, YELLOW);
	SetCharLineColor(3, YELLOW);
	
//	setBoxColor(0, 15, BLUR);
//	setBoxColor(16, 31, YELLOW);
//	setBoxColor(32, 47, MAGENTA);
//	setBoxColor(48, 64, CYAN);
	
}

/*
颜色移位
*/

void CrollColorChinese(){
 static u8 count=64;
	
//		setBoxColor(count-15, count-0, BLUR);
//		setBoxColor(count-31, count-16, YELLOW);
//		setBoxColor(count-47, count-32, MAGENTA);
//		setBoxColor(count-64, count-48, CYAN);
	
	if(--count == 0)
			count = 64;
}


//循环滚动汉字
//参数:几个汉字循环移动
void CrollCirChinese(u8 num){
	static u8 croll_count;
	static u8 one=0,Two=1,three=2,four=3,five=4;
	
	MoveOneBitChineseTwoScreen();
	if(croll_count++ == 15){
		croll_count = 0;
	//最后一个汉字移到屏幕最右面
	if(five == num){
		WriteTwoChineseScreen(one=num-3, Two=num-2, three=num-1, four=num,five=0);
		
	}
	else if(four==num){
		WriteTwoChineseScreen(one=num-2, Two=num-1, three=num, four=0,five=1);
		
	}
	else if(three==num){
		WriteTwoChineseScreen(one=num-1, Two=num, three=0, four=1,five=2);
		
	}
	else if(Two==num){
		WriteTwoChineseScreen(one=num, Two=0, three=1, four=2,five=3);
		
	}
	else if(one==num){
		WriteTwoChineseScreen(one=0, Two=1, three=2, four=3,five=4);
		one=0,Two=1,three=2,four=3,five=4;
	}	
	else{
	WriteTwoChineseScreen(++one,++Two,++three,++four,++five);	
		}
	}
		ChineseTwoScrenn_To_OneScreen(16);
}
