
import csv
from pathlib import Path
import matplotlib.pyplot as plt

# Paths
BASE_DIR = Path(__file__).resolve().parent
OUTPUT_DIR = BASE_DIR / "graphs"
OUTPUT_DIR.mkdir(exist_ok=True)

MAIN_CSV = BASE_DIR / "benchmark_results.csv"
SORTED_CSV = BASE_DIR / "sorted_shuffled_results.csv"


def read_csv(path):
    with open(path, "r", newline="", encoding="utf-8") as file:
        return list(csv.DictReader(file))


main_data = read_csv(MAIN_CSV)
sorted_data = read_csv(SORTED_CSV)

# Consistent structure names
structures = ["Unsorted Array", "Sorted Array", "AVL Tree"]

def normalize(name):
    if "Unsorted" in name:
        return "Unsorted Array"
    if "Sorted" in name:
        return "Sorted Array"
    return "AVL Tree"


def save_graph(filename):
    plt.tight_layout()
    plt.savefig(OUTPUT_DIR / filename, dpi=300, bbox_inches="tight")
    plt.close()
    print(f"Generated: {filename}")


# -------------------------------------------------
# GRAPH 1: INSERTION TIME - SORTED VS SHUFFLED
# -------------------------------------------------

plt.figure(figsize=(10, 6))

for order in ["Sorted", "Shuffled"]:
    values = []

    for structure in structures:
        row = next(
            r for r in sorted_data
            if normalize(r["Structure"]) == structure
            and r["Order"] == order
        )
        values.append(float(row["Insertion_us"]) / 1000)

    plt.plot(
        structures,
        values,
        marker="o",
        linewidth=2,
        markersize=8,
        label=order
    )

plt.title("Insertion Time: Sorted vs Shuffled Input")
plt.xlabel("Data Structures")
plt.ylabel("Insertion Time (ms)")
plt.legend(title="Input Order")
plt.grid(True, linestyle="--", alpha=0.5)
save_graph("multiline_insertion_comparison.png")


# -------------------------------------------------
# GRAPH 2: SEARCH TIME - SORTED VS SHUFFLED
# -------------------------------------------------

plt.figure(figsize=(10, 6))

for order in ["Sorted", "Shuffled"]:
    values = []

    for structure in structures:
        row = next(
            r for r in sorted_data
            if normalize(r["Structure"]) == structure
            and r["Order"] == order
        )
        values.append(float(row["Search_us"]) / 1000)

    plt.plot(
        structures,
        values,
        marker="o",
        linewidth=2,
        markersize=8,
        label=order
    )

plt.title("Search Time: Sorted vs Shuffled Input")
plt.xlabel("Data Structures")
plt.ylabel("Search Time (ms)")
plt.legend(title="Input Order")
plt.grid(True, linestyle="--", alpha=0.5)
save_graph("multiline_search_comparison.png")


# -------------------------------------------------
# GRAPH 3: OPERATION-WISE PERFORMANCE
# -------------------------------------------------

operations = {
    "Search": "Search_us",
    "Update": "Update_us",
    "Delete": "Delete_us",
    "Insert": "Insert_us"
}

plt.figure(figsize=(10, 6))

for structure in [
    "Unsorted Dynamic Array",
    "Sorted Array + Binary Search",
    "AVL Tree"
]:
    row = next(r for r in main_data if r["Structure"] == structure)

    values = [
        float(row[column]) / 1000
        for column in operations.values()
    ]

    plt.plot(
        list(operations.keys()),
        values,
        marker="o",
        linewidth=2,
        markersize=8,
        label=structure
    )

plt.title("Operation Performance Comparison")
plt.xlabel("Operations")
plt.ylabel("Execution Time (ms)")
plt.yscale("log")
plt.legend()
plt.grid(True, linestyle="--", alpha=0.5, which="both")
save_graph("multiline_operation_comparison.png")


print("\nAll 3 Multi-Line Graphs generated successfully!")
