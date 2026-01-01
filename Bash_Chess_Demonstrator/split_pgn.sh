# Hen Amar 318850518
#!/bin/bash
# A function to validate the arguments passed to the script
argValidation(){
    # Check if the number of arguments is correct (we require exactly 2 arguments)
    if [ $# -ne "2" ]; then
        echo "Usage: $0 <source_pgn_file> <destination_directory>"
        exit 1
    fi
    # Check if the first argument is a valid file using -f that checks if the file exists and is a regular file
    if [ ! -f "$1" ]; then
        echo "File '$1' does not exist"
        exit 1
    fi
    # Check if the second argument is a valid directory using -d that checks if the directory exists
    if [ ! -d "$2" ]; then
        # If the directory does not exist, create it using mkdir -p that creates the directory and any necessary parent directories
        mkdir -p $2
        echo "Created directory '$2' ."
    fi
}

# A function to split the PGN file into multiple files, each containing a single game
splitPgnGames(){
    local gameCounter=0
    local destFile=""
    local baseName=$(basename $1)
    local currentGame=""
    local newGame=true

    # Read the PGN file line by line
    while read -r line; do
        # If the line starts with "[Event ", it indicates the start of a new game
        if [[ $line == "[Event "* ]]; then 
            # If this is not the first game, save the previous game to a file
            if [ "$newGame" == false ]; then
                # Increment the game counter and create a new file for the current game
                gameCounter=$((gameCounter+1))
                # Create the destination file name using the base name of the source file and the game counter
                destFile="$2/${baseName%.*}_$gameCounter.pgn"
                # Save the current game to the destination file
                echo "$currentGame" > $destFile
                echo "Saved game to $destFile"
                newGame=true
            fi
            # Start a new game by resetting the current game variable
            newGame=false
            currentGame="$line"
        else
            # If the line does not start with "[Event ", it is part of the current game
            # Append the line to the current game variable
            currentGame="${currentGame}"$'\n'"${line}"
        fi
    # End of the while loop
    done < "$1"
    # After the loop, check if there is a current game to save
    # If the current game is not empty, save it to a file
    if [ "$newGame" == false ]; then
                gameCounter=$((gameCounter+1))
                destFile="$2/${baseName%.*}_$gameCounter.pgn"
                echo "$currentGame" > $destFile
                echo "Saved game to $destFile"
            fi
    echo "All games have been split and saved to '$2'"
}

argValidation $@
splitPgnGames $@