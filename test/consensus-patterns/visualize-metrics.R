library("magrittr")
library("ggplot2")

extrafont::loadfonts(quiet = TRUE)
theme_custom <- theme_minimal() +
  theme(axis.line = element_line(color = "black"),
        axis.title.x = element_text(margin = margin(t = 10)),
        axis.title.y = element_text(margin = margin(r = 10)),
        text = element_text(family = "CM Roman", size = 16))

df <- rio::import("benchmark-results.csv")

df_filtered <- df %>% 
  dplyr::filter(program_id != "cpp_unique") %>% 
  dplyr::mutate(plot_id = glue::glue("{program_id}_p{processors}")) %>%
  dplyr::mutate(Algorithm = dplyr::case_when(
    plot_id == "cpp_naive_p1" ~ "Naive",
    plot_id == "python_algo_5_p1" ~ "Reduced (v and v')",
    plot_id == "python_algo_5_p8" ~ "Parallel",
  ))

df_plot1 <- df_filtered %>% 
  dplyr::filter(processors == 8 | processors == 1) %>% 
  dplyr::filter(r == k) %>% 
  dplyr::select(plot_id, k, real_s, r, Algorithm)

plot1 <- ggplot(df_plot1, aes(x = k, y = real_s)) +
  geom_point(size = 2,
             cex = 2,
             shape = 21,
             aes(fill = Algorithm)) +
  geom_smooth(method = "lm",
              formula = y ~ exp(x),
              se = FALSE,
              aes(color = Algorithm)) +
  scale_fill_viridis_d() +
  scale_color_viridis_d() +
  scale_y_continuous(limits = c(-50,3100),
                     breaks = seq(from = 0, to = 3000, by = 500),
                     expand = c(0, 0)) +
  scale_x_continuous(limits = c(3,5),
                     breaks = seq(from = 3, to = 5, by = 1),
                     expand = c(0.01, 0.01)) +
  labs(x = "n",
       y = "Running time (s)") +
  theme_custom

df_plot2 <- df_filtered %>% 
  dplyr::filter(processors == 8 | processors == 1) %>% 
  dplyr::filter(k == 5) %>%  
  dplyr::select(plot_id, k, real_s, r, Algorithm)

plot2 <- ggplot(df_plot2, aes(x = r, y = real_s)) +
  geom_point(size = 2,
             cex = 2,
             shape = 21,
             aes(fill = Algorithm)) +
  geom_smooth(method = "lm",
              formula = y ~ exp(x),
              se = FALSE,
              aes(color = Algorithm)) +
  scale_fill_viridis_d() +
  scale_color_viridis_d() +
  scale_y_continuous(limits = c(-50,3100),
                     breaks = seq(from = 0, to = 3000, by = 500),
                     expand = c(0, 0)) +
  scale_x_continuous(limits = c(3,5),
                     breaks = seq(from = 3, to = 5, by = 1),
                     expand = c(0.01, 0.01)) +
  labs(x = "r",
       y = "Running time (s)") +
  theme_custom

df_plot3 <- df_filtered %>% 
  dplyr::filter(program_id == "python_algo_5") %>% 
  dplyr::filter(k == 5 & r == 5) %>% 
  dplyr::filter(processors < 11) %>% 
  dplyr::select(real_s, processors)

df_plot3_processor_1 <- df_plot3 %>%
  dplyr::filter(processors == 1)

baseline <- df_plot3_processor_1$real_s %>% 
  mean()

df_plot3_v2 <- df_plot3 %>% 
  dplyr::mutate(speedup = baseline / real_s)

plot3 <- ggplot(df_plot3_v2, aes(x = processors, y = speedup)) +
  geom_point(size = 2,
             cex = 2,
             shape = 21) +
  geom_smooth(method = "loess",
              se = FALSE,
              color = "black") +
  scale_y_continuous(limits = c(1,3.5),
                     breaks = seq(from = 1, to = 3, by = 1),
                     expand = c(0, 0)) +
  scale_x_continuous(limits = c(1,10),
                     breaks = seq(from = 1, to = 10, by = 1),
                     expand = c(0.01, 0.01)) +
  labs(x = "Num. of Processors",
       y = "Speedup Factor") +
  theme_custom

pdf("plot-1.pdf", width = 6, height = 3)
plot1
dev.off()

pdf("plot-2.pdf", width = 6, height = 3)
plot2
dev.off()

pdf("plot-3.pdf", width = 6, height = 3)
plot3
dev.off()
