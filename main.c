/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/22 17:29:13 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/02/22 17:29:17 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <string.h>

static void print_error_and_exit(t_stack *a, t_stack *b)
{
    free_stack(a);
    free_stack(b);
    write(2, "Error\n", 6);
    exit(1);
}

int main(int argc, char **argv)
{
    t_flags     flags;
    t_stack     a;
    t_stack     b;
    t_opcounts  ops;
    t_strategy  used;
    char        **expanded;
    int         start;
    double      disorder;

    if (argc < 2)
        return (0);

    a.top = NULL;
    a.size = 0;
    b.top = NULL;
    b.size = 0;
    memset(&ops, 0, sizeof(t_opcounts));

    start = parse_flags(argc, argv, &flags);
    if (start < 0)
        print_error_and_exit(&a, &b);

    expanded = expand_argv(argv, start);
    if (!expanded || parse_numbers(expanded, 0, &a) < 0)
    {
        free_split(expanded);
        print_error_and_exit(&a, &b);
    }
    free_split(expanded);

    /* ===== measure disorder BEFORE any move (6.3.2) ===== */
    disorder = compute_disorder(&a);

    if (is_sorted(&a))
    {
        if (flags.bench)
            bench_report(disorder, &ops,
                flags.has_selector ? flags.strategy : STRAT_ADAPTIVE);
        free_stack(&a);
        return (0);
    }

    /* ===== small cases (minimal operations) ===== */
    if (a.size == 2)
    {
        if (a.top->value > a.top->next->value)
            op_sa(&a, &ops);
    }
    else if (a.size == 3)
    {
        sort_medium(&a, &b, &ops);
    }
    else
    {
        used = choose_strategy(&flags, &a);

        if (used == STRAT_SIMPLE)
            selection_sort(&a, &b, &ops);
        else if (used == STRAT_MEDIUM)
            sort_medium(&a, &b, &ops);
        else if (used == STRAT_COMPLEX)
            chunk_sort(&a, &b, &ops);
        else
            adaptive_sort(&a, &b, &ops);
    }

    if (flags.bench)
        bench_report(disorder, &ops,
            flags.has_selector ? flags.strategy : STRAT_ADAPTIVE);

    free_stack(&a);
    free_stack(&b);
    return (0);
}
