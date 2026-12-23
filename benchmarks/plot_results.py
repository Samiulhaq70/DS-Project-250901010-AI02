import csv
import os
import matplotlib.pyplot as plt

# Folders are found from this file's location
here = os.path.dirname(os.path.abspath(__file__))
report = here   # save graphs next to the CSV
os.makedirs(report, exist_ok=True)

with open(os.path.join(here, "benchmark_results.csv")) as f:
    rows = list(csv.DictReader(f))


def make_plot(column, order, title, ylabel, filename, log=False):
    plt.figure(figsize=(7, 4.5))

    for name in ["Dynamic Array", "Singly Linked List", "Binary Search Tree"]:
        data = [r for r in rows
                if r["Data Structure"] == name and r["Input Order"] == order]
        x = [int(r["Dataset Size"]) for r in data]
        y = [float(r[column]) for r in data]
        plt.plot(x, y, marker="o", label=name)

    if log:
        plt.yscale("log")
        ylabel += " - log scale"

    plt.title(title)
    plt.xlabel("Number of rooms")
    plt.ylabel(ylabel)
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(os.path.join(report, filename), dpi=200)
    plt.close()


make_plot("Insertion Time (ms)", "Shuffled",
          "Insertion Time (Shuffled)", "Time (ms)", "insert_shuffled.png", True)
make_plot("Insertion Time (ms)", "Sorted",
          "Insertion Time (Sorted)", "Time (ms)", "insert_sorted.png", True)
make_plot("Mixed Operations Time (ms)", "Shuffled",
          "10,000 Mixed Operations (Shuffled)", "Time (ms)", "operations.png", True)
make_plot("Approx Memory (MB)", "Shuffled",
          "Estimated Structure Memory", "Memory (MB)", "memory.png")

print("4 graphs saved in the report folder.")