use std::collections::HashMap;
use std::fs::File;
use std::io::Read;


fn load_data<T>(path: &str) -> Box<[T]>
    where T: std::str::FromStr
{

    let mut data = Vec::new();

    let mut file = File::open(path).expect("Could not open file.");
    let mut string = String::new();
    file.read_to_string(&mut string).expect("Could not read from file.");

    for l in string.lines() {
        match l.parse::<T>() {
            Ok(num) => data.push(num),
            Err(_) => ()
        }
    }

    data.into_boxed_slice()
}

fn parse_frequencies(data: &[i32]) -> HashMap<i32, usize> {
    let mut freqs = HashMap::new();

    for n in data {
        *freqs.entry(*n).or_default() += 1;
    }

    freqs
}

fn sort_frequencies(freqs: &HashMap<i32, usize>) -> Box<[(i32, usize)]> {
    let mut sorted: Box<[(i32, usize)]> = freqs.iter().map(|(&k, &v)| (k, v)).collect();

    sorted.sort_unstable_by_key(|&(_, count)| std::cmp::Reverse(count));

    sorted
}


fn main() {
    let data = load_data::<i32>("input.txt");
    let frequencies = parse_frequencies(&data);
    let sorted = sort_frequencies(&frequencies);

    let most_common = sorted[0].0 * sorted[1].0 * sorted[2].0;
    println!("{}", most_common);

    let n = sorted.len();
    let least_common = sorted[n-1].0 * sorted[n-2].0 * sorted[n-3].0;
    println!("{}", least_common);
}
