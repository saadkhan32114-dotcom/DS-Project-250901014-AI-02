
import csv
import os
import sys
from datetime import datetime


INPUT_FILE = os.path.join("data", "911.csv")
OUTPUT_FILE = os.path.join("data", "911_2019_clean.csv")

TARGET_YEAR = 2019


def preprocess_911(input_file, output_file):

    if not os.path.isfile(input_file):
        print(f"ERROR: Input file not found: {input_file}")
        return

    if os.path.abspath(input_file) == os.path.abspath(output_file):
        print("ERROR: Input and output files must be different.")
        return

    total_rows = 0
    unreadable_timestamps = 0
    year_rows = 0
    duplicate_rows = 0
    invalid_coordinates = 0

    seen_records = set()

    temp_file = output_file + ".tmp"

    try:
        os.makedirs(os.path.dirname(output_file), exist_ok=True)

        with open(input_file, "r", newline="", encoding="utf-8-sig") as source:

            reader = csv.DictReader(source)

            required_columns = {
                "timeStamp", "lat", "lng"
            }

            if not reader.fieldnames or not required_columns.issubset(reader.fieldnames):
                print("ERROR: Required columns are missing.")
                print("Required:", required_columns)
                print("Found:", reader.fieldnames)
                return

            output_columns = ["RecordID"] + reader.fieldnames

            with open(temp_file, "w", newline="", encoding="utf-8") as target:

                writer = csv.DictWriter(
                    target,
                    fieldnames=output_columns
                )

                writer.writeheader()

                record_id = 1

                for row in reader:

                    total_rows += 1

                    timestamp = row.get("timeStamp", "").strip()

                    try:
                        date_value = datetime.strptime(
                            timestamp,
                            "%Y-%m-%d %H:%M:%S"
                        )
                    except ValueError:
                        unreadable_timestamps += 1
                        continue

                    if date_value.year != TARGET_YEAR:
                        continue

                    year_rows += 1

                    # Detect exact duplicate records
                    record_key = tuple(
                        row.get(column, "")
                        for column in reader.fieldnames
                    )

                    if record_key in seen_records:
                        duplicate_rows += 1
                        continue

                    seen_records.add(record_key)

                    # Check coordinate validity without modifying data
                    try:
                        latitude = float(row["lat"])
                        longitude = float(row["lng"])

                        if not (-90 <= latitude <= 90 and
                                -180 <= longitude <= 180):
                            invalid_coordinates += 1

                    except (ValueError, TypeError):
                        invalid_coordinates += 1

                    row["RecordID"] = record_id
                    writer.writerow(row)

                    record_id += 1

        # Replace output only after successful processing
        os.replace(temp_file, output_file)

        final_rows = record_id - 1

        print("\n========== PREPROCESSING REPORT ==========")
        print(f"Original rows:             {total_rows}")
        print(f"Unreadable timestamps:     {unreadable_timestamps}")
        print(f"Rows from {TARGET_YEAR}:            {year_rows}")
        print(f"Duplicate rows removed:    {duplicate_rows}")
        print(f"Invalid coordinates:       {invalid_coordinates}")
        print(f"Final cleaned rows:        {final_rows}")
        print(f"Output file:                {output_file}")
        print("==========================================")
        print("Preprocessing completed successfully!")

    except (OSError, csv.Error) as error:
        print(f"ERROR: {error}")

        if os.path.exists(temp_file):
            os.remove(temp_file)


if __name__ == "__main__":

    input_path = sys.argv[1] if len(sys.argv) > 1 else INPUT_FILE
    output_path = sys.argv[2] if len(sys.argv) > 2 else OUTPUT_FILE

    preprocess_911(input_path, output_path)
