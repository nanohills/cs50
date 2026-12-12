import csv
import sys


def main():

    if len(sys.argv) != 3:
        print(f"Usage: python {sys.argv[0]} /path/to/database.csv /path/to/sequence.txt")
        sys.exit(1)

    db_file = sys.argv[1]
    sequence_file = sys.argv[2]

    with open(db_file, newline="") as csvfile:
        reader = csv.DictReader(csvfile)
        if reader.fieldnames is None:
            return
        strs = reader.fieldnames[1:]  # every other field other than "name"
        db_data = list(reader)

    with open(sequence_file, "r") as f:
        sq_data = f.read()

    str_found = [longest_match(sq_data, s) for s in strs]

    for person in db_data:
        if str_found == [int(person[s]) for s in strs]:
            print(person["name"])
            return

    print("No match")


def longest_match(sequence, subsequence):
    """Returns length of longest run of subsequence in sequence."""

    # Initialize variables
    longest_run = 0
    subsequence_length = len(subsequence)
    sequence_length = len(sequence)

    # Check each character in sequence for most consecutive runs of subsequence
    for i in range(sequence_length):

        # Initialize count of consecutive runs
        count = 0

        # Check for a subsequence match in a "substring" (a subset of characters) within sequence
        # If a match, move substring to next potential match in sequence
        # Continue moving substring and checking for matches until out of consecutive matches
        while True:

            # Adjust substring start and end
            start = i + count * subsequence_length
            end = start + subsequence_length

            # If there is a match in the substring
            if sequence[start:end] == subsequence:
                count += 1

            # If there is no match in the substring
            else:
                break

        # Update most consecutive matches found
        longest_run = max(longest_run, count)

    # After checking for runs at each character in sequence, return longest run found
    return longest_run


main()
