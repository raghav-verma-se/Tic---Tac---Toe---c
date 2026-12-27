#include <stdio.h>
typedef struct scoreboard{
int player1_win;
int player2_win;
int draw;
} score;
void game(char player1, char player2, score *s);
int board_full(char board[3][3]);
int check_win(char board[3][3], char symbol);
void display_board(char board[3][3]);
void display_scoreboard(score *s);
int main(){
	score s = {0, 0, 0};
	char player1;
	char player2;
	printf("==========================\n");
	printf("WELCOME TO TIC TAC TOE GAME\n");
	printf("==========================\n");
	while (1){
		printf("Player 1 Choose [O] or [X] : ");
		scanf("%c", &player1);
		getchar();
		if (player1 != 'O' && player1 != 'X'){
			printf("Wrong Choice Choose Again \n");
		} else {
			break;
		}
	}
	if (player1=='O'){
	player2 = 'X';
	printf("Player 2 you got [%c]\n", player2);
	} else {
	player2 = 'O';
	printf("Player 2 you got [%c]\n", player2);
	}
	while (1){
		int ch;
		printf("\nPress 1 to Start Game \nPress 2 to Display ScoreBoard \nPress 3 to Exit : ");
		scanf("%d", &ch);
		switch (ch){
			case 1:
				game(player1, player2, &s);
				break;
			case 2:
				display_scoreboard(&s);
				break;
			case 3:
				printf("Exit...\n");
				printf("================\n");
				printf("FINAL SCOREBOARD\n");
				printf("================\n");
				printf("PLAYER 1 : %d\n", s.player1_win);
				printf("PLAYER 2 : %d\n", s.player2_win);
				printf("DRAW : %d\n", s.draw);
				return 0;
			default:
				printf("Wrong Choice Choose Again \n");
				break;
		}
	}
	return 0;
}
void game(char player1, char player2, score *s){
	char board[3][3] = {{'_', '_', '_'}, {'_', '_', '_'}, {'_', '_', '_'}};
	int count1=0, count2=0, draw=0;
	while (1){
		display_board(board);
		int move1, move2;
		while (1){
			if (board_full(board)==9){
				printf("It's Tie \n");
				s->draw++;
				draw=1;
				break;
			}
			printf("Player 1 Enter your move (1-9) : ");
			scanf("%d", &move1);
			if ((move1 >=1 && move1 <=3) && (board[0][move1-1] != '_')){
				printf("This Position is already choosen \n");
				} else if ((move1 >=4 && move1 <=6) && (board[1][move1-4] != '_')){
				printf("This Position is already choosen \n");
				} else if ((move1 >=7 && move1 <=9) && (board[2][move1-7] != '_')){
				printf("This Position is already choosen \n");
				} else if (move1 < 1 || move1 > 9){
				printf("Invalid Move Retry ! \n");
				} else {
				break;
				}
		}
		if (move1 >= 1 && move1 <= 3){
			board[0][move1-1] = player1;
		} else if (move1 >= 4 && move1 <= 6 ){
			board[1][move1-4] = player1;
		} else {
			board[2][move1-7] = player1;
		}
		display_board(board);
		if (check_win(board, player1) == 1){
			printf("Player 1 Congratulations You Win \n");
			s->player1_win++;
			count1=1;
			break;
		}
		while (1){
			if (board_full(board)==9){
				printf("It's Tie \n");
				s->draw++;
				draw=1;
				break;
			}
			printf("Player 2 Enter your move (1-9) : ");
			scanf("%d", &move2);
			if (move2 == move1){
				printf("This Position is already choosen \n");
			} else {
				if ((move2 >=1 && move2 <=3) && (board[0][move2-1] != '_')){
					printf("This Position is already choosen \n");
				} else if ((move2 >=4 && move2 <=6) && (board[1][move2-4] != '_')){
					printf("This Position is already choosen \n");
				} else if ((move2 >=7 && move2 <=9) && (board[2][move2-7] != '_')){
					printf("This Position is already choosen \n");
				} else if (move2 < 1 || move2 > 9){
					printf("Invalid Move Retry ! \n");
				} else {
					break;
				}
			}
		}
		if (move2 >= 1 && move2 <= 3){
			board[0][move2-1] = player2;
		} else if (move2 >= 4 && move2 <= 6 ){
			board[1][move2-4] = player2;
		} else {
			board[2][move2-7] = player2;
		}
		display_board(board);
		if (check_win(board, player2) == 1){
			printf("Player 2 Congratulations You Win \n");
			s->player2_win++;
			count2=1;
			break;
		}
		if (draw == 1){
			break;
		}
	}
	int ch;
	printf("==============================\n");
	printf("GAME OVER\n");
	printf("==============================\n\n");
	printf("FINAL BOARD\n\n");
	display_board(board);
	printf("\n");
	if (count1 == 1){
		printf("Player 1 Wins !\n");
	} else if (count2 == 1){
		printf("Player 2 Wins ! \n");
	} else if (draw == 1){
		printf("Match Draw ! \n");
	}
	printf("==============================\n");
	printf("PLAY AGAIN \n");
	printf("==============================\n\n");
	printf("1. Play Again \n2. Main Menu\n\n");
	printf("Enter Your Choice : ");
	scanf("%d", &ch);
	if (ch == 1){
		return game(player1, player2, s);
	} else if (ch==2){
		return;
	} else {
		printf("Wrong Choice Choose Again ! \n");
	}
}
int board_full(char board[3][3]){
	int count=0;
	for (int i=0; i<3; i++){
		for (int j=0; j<3; j++){
			if (board[i][j] != '_'){
				count++;
			}
		}
	}
	return count;
}
int check_win(char board[3][3], char symbol){
	if ((board[0][0] == symbol && board[0][1] == symbol && board[0][2] == symbol) || (board[1][0] == symbol && board[1][1] == symbol && board[1][2] == symbol) || (board[2][0] == symbol && board[2][1] == symbol && board[2][2] == symbol) || (board[0][0] == symbol && board[1][0] == symbol && board[2][0] == symbol) || (board[0][1] == symbol && board[1][1] == symbol && board[2][1] == symbol) || (board[0][2] == symbol && board[1][2] == symbol && board[2][2] == symbol) || (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) || (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)){
		return 1;
	}
	return 0;
}
void display_board(char board[3][3]){
	for (int i=0; i<3; i++){
		for (int j=0; j<3; j++){
			if (j==2){
				printf("%c", board[i][j]);
			} else {
				printf("%c\t|\t", board[i][j]);
			}
		}
	if (i==2){
		printf("\n");
	} else {
		printf("\n____   ______    ____ \n");
	}
	}
}
void display_scoreboard(score *s){
	printf("============\n");
	printf("SCOREBOARD\n");
	printf("============\n");
	printf("PLAYER 1 : %d\n", s->player1_win);
	printf("PLAYER 2 : %d\n", s->player2_win);
	printf("DRAW : %d\n", s->draw);
	}