#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <limits>
#include <algorithm>
#include <map>
#include <memory>
#include <iomanip>

// Method 1: Enhanced InfinityComparison with boolean indexing
class InfinityComparison {
private:
    double inf_value;
    std::vector<double> comparison_values;
    std::function<bool(double, double)> op;
    std::vector<bool> boolean_mask;

public:
    InfinityComparison(double inf_val, const std::vector<double>& comp_values, 
                      std::function<bool(double, double)> operation) 
        : inf_value(inf_val), comparison_values(comp_values), op(operation) {
        
        boolean_mask.reserve(comparison_values.size());
        for (const auto& value : comparison_values) {
            boolean_mask.push_back(op(inf_value, value));
        }
    }

    const std::vector<double>& get_original_values() const {
        return comparison_values;
    }

    const std::vector<bool>& get_boolean_mask() const {
        return boolean_mask;
    }

    template<typename T>
    std::vector<T> filter_by_mask(const std::vector<T>& data) const {
        std::vector<T> filtered;
        for (size_t i = 0; i < data.size() && i < boolean_mask.size(); ++i) {
            if (boolean_mask[i]) {
                filtered.push_back(data[i]);
            }
        }
        return filtered;
    }

    std::vector<double> get_masked_originals() const {
        std::vector<double> masked;
        for (size_t i = 0; i < comparison_values.size(); ++i) {
            if (boolean_mask[i]) {
                masked.push_back(comparison_values[i]);
            }
        }
        return masked;
    }
};

// Method 2: TrackedInfinity with boolean indexing support
class TrackedInfinity {
private:
    double value;
    std::vector<double> last_comparison_values;
    std::string last_operation;
    std::vector<bool> last_boolean_mask;

public:
    TrackedInfinity() : value(std::numeric_limits<double>::infinity()) {}

    std::vector<bool> compare_array(const std::vector<double>& other_array, 
                                   const std::string& operation = ">=") {
        last_comparison_values = other_array;
        last_operation = operation;
        last_boolean_mask.clear();
        last_boolean_mask.reserve(other_array.size());

        for (const auto& val : other_array) {
            bool result = false;
            if (operation == ">=") {
                result = value >= val;
            } else if (operation == "<=") {
                result = value <= val;
            } else if (operation == ">") {
                result = value > val;
            } else if (operation == "<") {
                result = value < val;
            } else if (operation == "==") {
                result = value == val;
            }
            last_boolean_mask.push_back(result);
        }

        return last_boolean_mask;
    }

    const std::vector<bool>& get_last_mask() const {
        return last_boolean_mask;
    }

    template<typename T>
    std::vector<T> filter_data(const std::vector<T>& data) const {
        std::vector<T> filtered;
        for (size_t i = 0; i < data.size() && i < last_boolean_mask.size(); ++i) {
            if (last_boolean_mask[i]) {
                filtered.push_back(data[i]);
            }
        }
        return filtered;
    }

    std::vector<double> get_true_values() const {
        std::vector<double> true_values;
        for (size_t i = 0; i < last_comparison_values.size(); ++i) {
            if (last_boolean_mask[i]) {
                true_values.push_back(last_comparison_values[i]);
            }
        }
        return true_values;
    }
};

// Method 3: Context manager equivalent with RAII
class InfinityContext {
private:
    struct ComparisonData {
        double inf_value;
        std::vector<double> comparison_values;
        std::string operation;
        std::vector<bool> boolean_mask;
        std::vector<size_t> true_indices;
        std::vector<double> true_values;
    };

    std::vector<ComparisonData> comparisons;
    std::vector<bool> current_mask;

public:
    std::vector<bool> compare_array(double inf_val, const std::vector<double>& other_array,
                                   const std::string& operation = ">=") {
        ComparisonData comp_data;
        comp_data.inf_value = inf_val;
        comp_data.comparison_values = other_array;
        comp_data.operation = operation;
        
        comp_data.boolean_mask.reserve(other_array.size());
        
        for (size_t i = 0; i < other_array.size(); ++i) {
            bool result = false;
            if (operation == ">=") {
                result = inf_val >= other_array[i];
            } else if (operation == "<=") {
                result = inf_val <= other_array[i];
            } else if (operation == ">") {
                result = inf_val > other_array[i];
            } else if (operation == "<") {
                result = inf_val < other_array[i];
            } else if (operation == "==") {
                result = inf_val == other_array[i];
            }
            
            comp_data.boolean_mask.push_back(result);
            
            if (result) {
                comp_data.true_indices.push_back(i);
                comp_data.true_values.push_back(other_array[i]);
            }
        }

        comparisons.push_back(comp_data);
        current_mask = comp_data.boolean_mask;
        
        return comp_data.boolean_mask;
    }

    template<typename T>
    std::vector<T> apply_mask(const std::vector<T>& data, int mask_index = -1) const {
        if (comparisons.empty()) return {};
        
        size_t index = (mask_index < 0) ? comparisons.size() - 1 : mask_index;
        if (index >= comparisons.size()) return {};

        const auto& mask = comparisons[index].boolean_mask;
        std::vector<T> filtered;
        
        for (size_t i = 0; i < data.size() && i < mask.size(); ++i) {
            if (mask[i]) {
                filtered.push_back(data[i]);
            }
        }
        
        return filtered;
    }

    std::vector<size_t> get_indices_where_true(int mask_index = -1) const {
        if (comparisons.empty()) return {};
        
        size_t index = (mask_index < 0) ? comparisons.size() - 1 : mask_index;
        if (index >= comparisons.size()) return {};
        
        return comparisons[index].true_indices;
    }
};

// Method 4: Advanced boolean indexing with multiple conditions
class InfinityMaskGenerator {
public:
    struct MaskResult {
        std::vector<double> original_values;
        std::map<std::string, std::vector<bool>> masks;
        
        template<typename T>
        std::vector<T> filter_data(const std::vector<T>& data, const std::string& operation) const {
            auto it = masks.find(operation);
            if (it == masks.end()) return {};
            
            const auto& mask = it->second;
            std::vector<T> filtered;
            
            for (size_t i = 0; i < data.size() && i < mask.size(); ++i) {
                if (mask[i]) {
                    filtered.push_back(data[i]);
                }
            }
            
            return filtered;
        }
    };

    static MaskResult generate_masks(const std::vector<double>& values, 
                                   const std::vector<std::string>& operations) {
        MaskResult result;
        result.original_values = values;
        
        double inf_val = std::numeric_limits<double>::infinity();
        
        for (const auto& op : operations) {
            std::vector<bool> mask;
            mask.reserve(values.size());
            
            for (const auto& val : values) {
                bool comparison_result = false;
                if (op == ">=") {
                    comparison_result = inf_val >= val;
                } else if (op == "<=") {
                    comparison_result = inf_val <= val;
                } else if (op == ">") {
                    comparison_result = inf_val > val;
                } else if (op == "<") {
                    comparison_result = inf_val < val;
                } else if (op == "==") {
                    comparison_result = inf_val == val;
                }
                mask.push_back(comparison_result);
            }
            
            result.masks[op] = mask;
        }
        
        return result;
    }
};

// Method 5: DataFrame-like functionality
template<typename T>
class SimpleDataFrame {
private:
    std::vector<double> values_column;
    std::vector<T> data_column;
    std::vector<std::string> categories_column;

public:
    SimpleDataFrame(const std::vector<double>& values, 
                   const std::vector<T>& data,
                   const std::vector<std::string>& categories) 
        : values_column(values), data_column(data), categories_column(categories) {}

    struct FilterResult {
        std::vector<bool> boolean_mask;
        std::vector<double> filtered_values;
        std::vector<T> filtered_data;
        std::vector<std::string> filtered_categories;
        std::vector<size_t> filtered_indices;
    };

    FilterResult infinity_filter(const std::string& operation = ">=") const {
        FilterResult result;
        double inf_val = std::numeric_limits<double>::infinity();
        
        result.boolean_mask.reserve(values_column.size());
        
        for (size_t i = 0; i < values_column.size(); ++i) {
            bool comparison_result = false;
            if (operation == ">=") {
                comparison_result = inf_val >= values_column[i];
            } else if (operation == "<=") {
                comparison_result = inf_val <= values_column[i];
            } else if (operation == ">") {
                comparison_result = inf_val > values_column[i];
            } else if (operation == "<") {
                comparison_result = inf_val < values_column[i];
            } else if (operation == "==") {
                comparison_result = inf_val == values_column[i];
            }
            
            result.boolean_mask.push_back(comparison_result);
            
            if (comparison_result) {
                result.filtered_values.push_back(values_column[i]);
                result.filtered_data.push_back(data_column[i]);
                result.filtered_categories.push_back(categories_column[i]);
                result.filtered_indices.push_back(i);
            }
        }
        
        return result;
    }

    void print() const {
        std::cout << "Values\tData\tCategories\n";
        for (size_t i = 0; i < values_column.size(); ++i) {
            std::cout << values_column[i] << "\t" << data_column[i] << "\t" 
                     << categories_column[i] << "\n";
        }
    }
};

// Method 6: Chained boolean operations with infinity
class ChainedInfinityMask {
private:
    std::vector<double> values;
    std::vector<bool> current_mask;
    std::vector<std::string> operations_history;

public:
    ChainedInfinityMask(const std::vector<double>& vals) : values(vals) {
        current_mask.assign(values.size(), true);  // Start with all true
    }

    ChainedInfinityMask& inf_greater_equal(const double* threshold = nullptr) {
        std::vector<bool> new_mask;
        new_mask.reserve(values.size());
        
        double inf_val = std::numeric_limits<double>::infinity();
        
        if (threshold == nullptr) {
            for (const auto& val : values) {
                new_mask.push_back(inf_val >= val);
            }
            operations_history.push_back("∞ >= values");
        } else {
            for (size_t i = 0; i < values.size(); ++i) {
                new_mask.push_back(inf_val >= *threshold);
            }
            operations_history.push_back("∞ >= " + std::to_string(*threshold));
        }
        
        // Apply AND operation with current mask
        for (size_t i = 0; i < current_mask.size(); ++i) {
            current_mask[i] = current_mask[i] && new_mask[i];
        }
        
        return *this;
    }

    ChainedInfinityMask& value_greater_than(double threshold) {
        std::vector<bool> new_mask;
        new_mask.reserve(values.size());
        
        for (const auto& val : values) {
            new_mask.push_back(val > threshold);
        }
        
        // Apply AND operation with current mask
        for (size_t i = 0; i < current_mask.size(); ++i) {
            current_mask[i] = current_mask[i] && new_mask[i];
        }
        
        operations_history.push_back("values > " + std::to_string(threshold));
        return *this;
    }

    const std::vector<bool>& get_mask() const {
        return current_mask;
    }

    template<typename T>
    std::vector<T> apply_to_data(const std::vector<T>& data) const {
        std::vector<T> filtered;
        for (size_t i = 0; i < data.size() && i < current_mask.size(); ++i) {
            if (current_mask[i]) {
                filtered.push_back(data[i]);
            }
        }
        return filtered;
    }

    std::vector<double> get_filtered_values() const {
        std::vector<double> filtered;
        for (size_t i = 0; i < values.size(); ++i) {
            if (current_mask[i]) {
                filtered.push_back(values[i]);
            }
        }
        return filtered;
    }

    const std::vector<std::string>& get_operations_history() const {
        return operations_history;
    }
};

// Utility functions for printing
template<typename T>
void print_vector(const std::vector<T>& vec, const std::string& label) {
    std::cout << label << ": [";
    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << vec[i];
        if (i < vec.size() - 1) std::cout << ", ";
    }
    std::cout << "]\n";
}

void print_bool_vector(const std::vector<bool>& vec, const std::string& label) {
    std::cout << label << ": [";
    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << (vec[i] ? "true" : "false");
        if (i < vec.size() - 1) std::cout << ", ";
    }
    std::cout << "]\n";
}

int main() {
    // Method 1: Enhanced InfinityComparison with boolean indexing
    std::vector<double> data = {1, 5, 10, -3, 0, 100, 7};
    std::vector<std::string> labels = {"a", "b", "c", "d", "e", "f", "g"};
    
    auto ge_op = [](double a, double b) { return a >= b; };
    InfinityComparison comp(std::numeric_limits<double>::infinity(), data, ge_op);
    
    std::cout << "Method 1: InfinityComparison with Boolean Indexing\n";
    print_vector(comp.get_original_values(), "Original values");
    print_bool_vector(comp.get_boolean_mask(), "Boolean mask (∞ >= values)");
    print_vector(comp.filter_by_mask(labels), "Filtered labels");
    print_vector(comp.get_masked_originals(), "Values where ∞ >= value is True");
    
    std::cout << "\n" << std::string(60, '=') << "\n\n";
    
    // Method 2: TrackedInfinity with boolean indexing support
    TrackedInfinity tracked_inf;
    std::vector<double> test_values = {2, -5, 15, 0, 8, -10};
    std::vector<std::string> colors = {"red", "blue", "green", "yellow", "purple", "orange"};
    
    auto mask = tracked_inf.compare_array(test_values, ">=");
    
    std::cout << "Method 2: TrackedInfinity with Array Comparison\n";
    print_vector(test_values, "Test values");
    print_bool_vector(mask, "Boolean mask (∞ >= values)");
    print_vector(tracked_inf.filter_data(colors), "Filtered colors");
    print_vector(tracked_inf.get_true_values(), "Values where condition is True");
    
    std::cout << "\n" << std::string(60, '=') << "\n\n";
    
    // Method 3: Context manager equivalent
    InfinityContext ctx;
    std::vector<double> numbers = {3, -2, 12, 0, 7, -8, 15};
    std::vector<std::string> names = {"Alice", "Bob", "Charlie", "David", "Eve", "Frank", "Grace"};
    
    auto mask3 = ctx.compare_array(std::numeric_limits<double>::infinity(), numbers, ">=");
    
    std::cout << "Method 3: Context Manager with Boolean Indexing\n";
    print_vector(numbers, "Original numbers");
    print_bool_vector(mask3, "Boolean mask");
    print_vector(ctx.apply_mask(names), "Filtered names");
    print_vector(ctx.get_indices_where_true(), "Indices where True");
    
    std::cout << "\n" << std::string(60, '=') << "\n\n";
    
    // Method 4: Advanced boolean indexing with multiple conditions
    std::vector<double> sample_data = {4, -1, 9, 0, 6, -3};
    std::vector<std::string> sample_labels = {"A", "B", "C", "D", "E", "F"};
    
    auto result = InfinityMaskGenerator::generate_masks(sample_data, {">=", ">", "=="});
    
    std::cout << "Method 4: Multiple Boolean Masks\n";
    print_vector(result.original_values, "Original values");
    
    for (const auto& [op, mask] : result.masks) {
        print_bool_vector(mask, "Mask for ∞ " + op + " values");
        auto filtered = result.filter_data(sample_labels, op);
        print_vector(filtered, "Filtered labels for '" + op + "'");
        std::cout << "\n";
    }
    
    std::cout << std::string(60, '=') << "\n\n";
    
    // Method 5: DataFrame-like functionality
    SimpleDataFrame<std::string> df({5, -2, 10, 0, 8, -5, 12},
                                   {"John", "Jane", "Bob", "Alice", "Charlie", "Diana", "Eve"},
                                   {"A", "B", "A", "C", "B", "C", "A"});
    
    std::cout << "Method 5: DataFrame Boolean Indexing\n";
    std::cout << "Original DataFrame:\n";
    df.print();
    std::cout << "\n";
    
    auto filter_result = df.infinity_filter(">=");
    print_bool_vector(filter_result.boolean_mask, "Boolean mask (∞ >= values)");
    std::cout << "\nFiltered DataFrame:\n";
    std::cout << "Values\tData\tCategories\n";
    for (size_t i = 0; i < filter_result.filtered_values.size(); ++i) {
        std::cout << filter_result.filtered_values[i] << "\t" 
                 << filter_result.filtered_data[i] << "\t" 
                 << filter_result.filtered_categories[i] << "\n";
    }
    print_vector(filter_result.filtered_indices, "Filtered indices");
    
    std::cout << "\n" << std::string(60, '=') << "\n\n";
    
    // Method 6: Chained boolean operations with infinity
    std::vector<double> test_values6 = {1, 5, -3, 10, 0, 8, -1, 15};
    std::vector<std::string> test_items = {"item1", "item2", "item3", "item4", 
                                          "item5", "item6", "item7", "item8"};
    
    std::cout << "Method 6: Chained Boolean Operations\n";
    print_vector(test_values6, "Original values");
    print_vector(test_items, "Original items");
    
    ChainedInfinityMask chain(test_values6);
    auto final_mask = chain.inf_greater_equal()
                           .value_greater_than(0)
                           .get_mask();
    
    std::cout << "Operations applied: [";
    auto history = chain.get_operations_history();
    for (size_t i = 0; i < history.size(); ++i) {
        std::cout << history[i];
        if (i < history.size() - 1) std::cout << ", ";
    }
    std::cout << "]\n";
    
    print_bool_vector(final_mask, "Final boolean mask");
    print_vector(chain.apply_to_data(test_items), "Filtered items");
    print_vector(chain.get_filtered_values(), "Filtered values");
    
    return 0;
}
