public class Main {
    private static int runOnce(String mode) throws InterruptedException {
        Thread worker1;
        Thread worker2;
        Thread worker3;

        if ("with-lock".equals(mode)) {
            ResourcesExploiterWithLock resource = new ResourcesExploiterWithLock(0);
            worker1 = new ThreadedWorkerWithLock(resource);
            worker2 = new ThreadedWorkerWithLock(resource);
            worker3 = new ThreadedWorkerWithLock(resource);
            worker1.start();
            worker2.start();
            worker3.start();
            worker1.join();
            worker2.join();
            worker3.join();
            return resource.getRsc();
        }

        ResourcesExploiter resource = new ResourcesExploiter(0);
        if ("with-sync".equals(mode)) {
            worker1 = new ThreadedWorkerWithSync(resource);
            worker2 = new ThreadedWorkerWithSync(resource);
            worker3 = new ThreadedWorkerWithSync(resource);
        } else {
            worker1 = new ThreadedWorkerWithoutSync(resource);
            worker2 = new ThreadedWorkerWithoutSync(resource);
            worker3 = new ThreadedWorkerWithoutSync(resource);
        }

        worker1.start();
        worker2.start();
        worker3.start();
        worker1.join();
        worker2.join();
        worker3.join();
        return resource.getRsc();
    }

    public static void main(String[] args) throws InterruptedException {
        String mode = args.length > 0 ? args[0] : "without-sync";
        int runs = args.length > 1 ? Integer.parseInt(args[1]) : 1;

        for (int i = 1; i <= runs; i++) {
            int result = runOnce(mode);
            System.out.printf("Run %d (%s): rsc = %d%n", i, mode, result);
        }
    }
}
