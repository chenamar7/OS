# Hen Amar 318850518
#!/bin/bash
# Declaring golbal variables
declare -a board
currentMove=0
# A function to display the metadata from the PGN file
displayMeta(){
    echo "Metadata from PGN file:"
    local metaFile=$1
    while read -r line; do 
        # Check if the line starts with "["
        # If it does, print the line as it contains metadata
        if [[ $line == "["* ]]; then
            echo $line
        fi
    done < $metaFile
}

# A function to parse the moves from the PGN file using the given Python script
getMoves(){
    local movesFile=$1
    # using first cat to read the file and then passing it to the python script
    # The python script parses the moves and returns them as a space-separated string
    # Save the moves in a variable
    moves=$(python3 parse_moves.py "$(cat "$movesFile")")
    # Saving the moves in an array as we know the moves are space separated
    # using IFS to split the moves string into an array
    # Using <<< to append the moves string to the array
    IFS=' ' read -ra move_array <<< "$moves"
}

# A function to initialize the chess board
initBoard(){
    # Initialize the board with no pieces
    # Using a loop to fill the board with empty spaces
    # The board is represented as a 1D array with 64 elements (8x8)
    for i in {0..63}; do
        board[$i]="."
    done
    
    # Setting up the initial position of the small letters pieces
    board[0]="r"; board[1]="n"; board[2]="b"; board[3]="q"
    board[4]="k"; board[5]="b"; board[6]="n"; board[7]="r"

    for i in {8..15}; do
        board[$i]="p"
    done

    # Setting up the initial position of the capital letters pieces
    for i in {48..55}; do
        board[$i]="P"
    done

    board[56]="R"; board[57]="N"; board[58]="B"; board[59]="Q"
    board[60]="K"; board[61]="B"; board[62]="N"; board[63]="R"
}

# A function to display the chess board and the current move
displayBoard(){
    echo "Move $currentMove/${#move_array[@]}"
    board=$1
    echo "  a b c d e f g h"
    for row in {0..7}; do
        echo -n "$((8-row)) "
        for col in {0..7}; do
            index=$((row*8 + col))
            echo -n "${board[$index]} "
        done
        echo "$((8-row))"
    done
    echo "  a b c d e f g h"
}

# A function to convert the column letter to a number
getJ(){
    local j=$1
    # Converting the letter to an ASCII value 
    j=$(printf "%d" "'$j")
    # Subtracting 97 to get the actual column number
    j=$((j - 97))
    # Returning the column number
    echo $j   
}

# A function to check if the move is a promotion
isPromotion(){
    local from=$1
    local to=$2
    local piece=${board[$from]}
    # Check if the piece is a pawn and if it has reached the promotion ranks
    if [[ $piece == "p" && $to -ge 56 ]]; then
        return 0
    elif [[ $piece == "P" && $to -le 7 ]]; then
        return 0
    fi
    return 1
}

# A function to check if the move is a castling move
isCastling(){
    local from=$1
    local to=$2
    local piece=${board[$from]}
    # Check if the piece is a king and if it is in the starting position
    # Check if the move is a castling move by checking the destination square
    if [[ $piece == "K" && $from -eq 60 ]]; then
        if [[ $to -eq 62 || $to -eq 58 ]]; then
            return 0
        fi
    elif [[ $piece == "k" && $from -eq 4 ]]; then
        if [[ $to -eq 6 || $to -eq 2 ]]; then
            return 0
        fi
    fi
    return 1
}

# A function to check if the move is an en passant move
isPassant(){
    local from=$1
    local to=$2
    local piece=${board[$from]}
    # Check if the piece is a pawn and if it is moving diagonally to an empty square
    local fromRow=$((from / 8))
    local fromCol=$((from % 8))
    local toRow=$((to / 8))
    local toCol=$((to % 8))
    if [[ ($piece == 'P' || $piece == 'p') && $fromRow != $toRow && $fromCol != $toCol && ${board[$to]} == '.' ]]; then
        return 0
    fi
    return 1
}

# A function to handle the en passant move
handleEnPassant(){
    local from=$1
    local to=$2
    local piece=${board[$from]}
    local fromRow=$((from / 8))
    local toCol=$((to % 8))

    # Find the spot of the pawn that is being captured and remove it
    local cappedPawn=$((fromRow*8 + toCol))
    board[$cappedPawn]="."
}

# A function to handle the castling move
handleCastling(){
    local from=$1
    local to=$2
    local piece=${board[$from]}
    # note that the king itself is already moved in the makeMove function
    # If the piece is a capital king 
    if [[ $piece == "K" ]]; then 
        # If the move is a right castling move 
        if [[ $to -eq 62 ]]; then
            # Move the rook to the left
            board[61]="R"
            board[63]="."
        # If the move is a left castling move
        elif [[ $to -eq 58 ]]; then
            # Move the rook to the right
            board[59]="R"
            board[56]="."
        fi
    # If the piece is a small king
    elif [[ $piece == "k" ]]; then
        # If the move is a right castling move
        if [[ $to -eq 6 ]]; then
            # Move the rook to the left
            board[5]="r"
            board[7]="."
        # If the move is a left castling move
        elif [[ $to -eq 2 ]]; then
            # Move the rook to the right
            board[3]="r"
            board[0]="."
        fi
    fi
}

# A function to handle the promotion move
handlePromotion(){
    local from=$1
    local to=$2
    local promotionPiece=$3
    local piece=${board[$from]}
    # Replace the pawn with the wanted promotion piece
    board[$to]="$promotionPiece"
}

# A function to simulate the game
gameSim(){
    currentMove=0
    local fromJ=""
    local formI=""
    local toJ=""
    local toI=""
    local from=""
    local to=""
    local -a calculatedfrom=()
    local -a calculatedto=()
    space=0
    while true; do
        # Sawllow the space/enter/tab key to fit the automated check
        if [[ $space -eq 0 ]]; then
            echo -n "Press 'd' to move forward, 'a' to move back, 'w' to go to the start, 's' to go to the end, 'q' to quit: "
        fi
        # Read a single character from the user
        read -r -n 1 key
        space=0
        # Check if the key is a space, enter, or tab
        # If it is, continue to the next iteration
        if [[ -z "$key" || "$key" == $'\t' || "$key" == " " ]]; then
            space=1
            continue
        fi
        case $key in 
            d)  if [[ $currentMove -ge ${#move_array[@]} ]]; then
                echo "No more moves available."
                else 
                    # Get the from and to positions from the move array
                    fromJ=${move_array[$currentMove]:0:1}  
                    # Convert the column letter to a number
                    fromJ=$(getJ $fromJ)                   
                    fromI=${move_array[$currentMove]:1:1}  
                    # Convert the row number as it is inverted
                    fromI=$((8 - $fromI))     
                    # Calculate the index of the from position            
                    from=$((fromI*8 + fromJ))             

                    # Same action for the to position
                    toJ=${move_array[$currentMove]:2:1}    
                    toJ=$(getJ $toJ)                       
                    toI=${move_array[$currentMove]:3:1}    
                    toI=$((8 - $toI))                     
                    to=$((toI*8 + toJ))                   
                    promotionPiece=""
                    # Check if the move is a promotion move and get the promotion piece
                    if [[ ${#move_array[$currentMove]} -ge 5 ]]; then
                        promotionPiece=${move_array[$currentMove]:4:1}
                    fi
                    # save the from and to positions in the calculated arrays for later use
                    calculatedfrom+=($from)
                    calculatedto+=($to)
                    # Make the move
                    makeMove $from $to $promotionPiece
                    # increment the current move
                    ((currentMove++))
                    # Display the board
                    displayBoard $board
                fi
                ;;
            a)  if [[ $currentMove -le 0 ]]; then
                displayBoard $board
                else 
                    ((currentMove--))
                    # Remove the last from and to positions from the calculated arrays
                    unset 'calculatedfrom[${#calculatedfrom[@]}-1]'
                    unset 'calculatedto[${#calculatedto[@]}-1]'
                    # initialize the board and simulate the moves until the new current move
                    initBoard
                    promotionPiece=""
                    for ((j=0; j<currentMove; j++)); do
                        if [[ ${#move_array[$j]} -ge 5 ]]; then
                            promotionPiece=${move_array[$j]:4:1}
                        fi
                        makeMove ${calculatedfrom[$j]} ${calculatedto[$j]} $promotionPiece
                    done
                    displayBoard $board
                fi
                ;;
            w)  currentMove=0
                calculatedfrom=()
                calculatedto=()
                initBoard
                displayBoard $board
                ;;
            s)  currentMove=0
                initBoard
                calculatedfrom=()
                calculatedto=()
        
                while [ $currentMove -lt ${#move_array[@]} ]; do
                    
                    fromJ=${move_array[$currentMove]:0:1}
                    fromJ=$(getJ $fromJ)
                    fromI=${move_array[$currentMove]:1:1}
                    fromI=$((8 - $fromI))
                    from=$((fromI*8 + fromJ))
            
                    
                    toJ=${move_array[$currentMove]:2:1}
                    toJ=$(getJ $toJ)
                    toI=${move_array[$currentMove]:3:1}
                    toI=$((8 - $toI))
                    to=$((toI*8 + toJ))
                    promotionPiece=""
                    if [[ ${#move_array[$currentMove]} -ge 5 ]]; then
                        promotionPiece=${move_array[$currentMove]:4:1}
                    fi
                    
                    calculatedfrom+=($from)
                    calculatedto+=($to)
                    makeMove $from $to $promotionPiece
                    ((currentMove++))
                done
                displayBoard $board
                ;;
            q)  echo "Exiting."
                echo "End of game."
                exit 0
                ;;
            *) echo "Invalid key pressed: $key"
                ;;
        esac
    done
}

# A function to validate the arguments passed to the script
argValidation(){
    # Check if the number of arguments is correct (we require exactly 1 argument)
    if [ $# -ne "1" ]; then
        echo "Usage: $0 <pgn_file>"
        exit 1
    fi

    # Check if the first argument is a valid file using -f that checks if the file exists and is a regular file
    if [ ! -f "$1" ]; then
        echo "File does not exist: $1"
        exit 1
    fi
}

# A function to make the move on the board
makeMove(){
    local from=$1
    local to=$2
    local promotionPiece=$3

    # Check for castling
    if isCastling $from $to; then
        handleCastling $from $to
    fi
    # Check for en passant
    if isPassant $from $to; then
        handleEnPassant $from $to
    fi
    # Make the move
    local piece=${board[$from]}
    board[$from]="."
    board[$to]=$piece
    # Check for promotion
    if isPromotion $from $to; then
        handlePromotion $from $to $promotionPiece
    fi
}
# Main script execution
argValidation $@
displayMeta $1
getMoves $1
initBoard
displayBoard $board 
gameSim